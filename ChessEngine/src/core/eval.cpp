#include "eval.hpp"
#include "movegen.hpp"

#include <algorithm>
#include <bit>
#include <cstdlib>

// S with a middlegame and endgame part. The eval blends them
// Both halfs live in one int. endgame is in the top 16
struct S
{
	uint32_t value = 0;
	constexpr S() = default;
	constexpr S(int m, int e) : value(((uint32_t)e << 16) + (uint32_t)m) {}
	constexpr int mg() const { return (int16_t)(uint16_t)value; }
	constexpr int eg() const { return (int16_t)(uint16_t)((value + 0x8000) >> 16); }
};

constexpr S Raw(uint32_t v) { S s; s.value = v; return s; }
constexpr S operator+(S a, S b) { return Raw(a.value + b.value); }
constexpr S operator-(S a, S b) { return Raw(a.value - b.value); }
constexpr S operator*(S a, int k) { return Raw(a.value * (uint32_t)k); }
constexpr S operator+=(S& a, S b) { a.value += b.value; return a; }
constexpr S operator-=(S& a, S b) { a.value -= b.value; return a; }

// Header with compilation of all the eval terms
#include "evalParams.hpp"

// Easy to use structs bc it doesn't start with NONE
enum { PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };

// The material + PST tables that BitboardBoard keeps it running totals with
constexpr PsqTables MakePsqTables()
{
	PsqTables t{};
	for (int c = 0; c < 2; ++c)
	{
		for (int type = PAWN; type <= KING; ++type)
		{
			for (int sq = 0; sq < 64; ++sq)
			{
				S value = PST[type][c == 0 ? sq : sq ^ 56];
				if (type != KING)
					value = value + PieceValue[type];
				t.mg[c][type][sq] = value.mg();
				t.eg[c][type][sq] = value.eg();
			}
		}
	}

	return t;
}

extern const PsqTables Psq = MakePsqTables();

enum { WHITE, BLACK };

constexpr Bitboard FileABB = 0x0101010101010101ULL;
constexpr Bitboard FileHBB = FileABB << 7;
constexpr Bitboard Center = (1ULL << 27) | (1ULL << 28) | (1ULL << 35) | (1ULL << 36); // d5 e5 d4 e4
constexpr Bitboard LightSquares = 0x55AA55AA55AA55AAULL;

constexpr Bitboard FileBB(int f) { return FileABB << f; }
constexpr Bitboard RowBB(int r) { return 0xFFULL << (8 * r); }
constexpr int Row(int sq) { return sq >> 3; }
constexpr int Col(int sq) { return sq & 7; }

// Rank as seen by color c. 0 = own back rank, 7 = pawns promote
constexpr int RelRank(int c, int sq) { return c == WHITE ? 7 - Row(sq) : Row(sq); }
constexpr Bitboard RelRankBB(int c, int r) { return RowBB(c == WHITE ? 7 - r : r); }

// One square toward the enemy (Up) or toward us
constexpr Bitboard Up(int c, Bitboard b) { return c == WHITE ? b >> 8 : b << 8; }
constexpr Bitboard Down(int c, Bitboard b) { return c == WHITE ? b << 8 : b >> 8; }

constexpr Bitboard PawnAttacksBB(int c, Bitboard p)
{
	return c == WHITE ? ((p & ~FileABB) >> 9) | ((p & ~FileHBB) >> 7)
		: ((p & ~FileABB) << 7) | ((p & ~FileHBB) << 9);
}
constexpr Bitboard PawnDoubleAttacksBB(int c, Bitboard p)
{
	return c == WHITE ? ((p & ~FileABB) >> 9) & ((p & ~FileHBB) >> 7)
		: ((p & ~FileABB) << 7) & ((p & ~FileHBB) << 9);
}
inline int LSB(Bitboard b) { return std::countr_zero(b); }
inline int MSB(Bitboard b) { return 63 - std::countl_zero(b); }
inline int PopLSB(Bitboard& b) { int s = std::countr_zero(b); b &= b - 1; return s; }
inline int Count(Bitboard b) { return std::popcount(b); }

constexpr Bitboard QueenSide = FileBB(0) | FileBB(1) | FileBB(2) | FileBB(3);
constexpr Bitboard CenterFiles = FileBB(2) | FileBB(3) | FileBB(4) | FileBB(5);
constexpr Bitboard KingSide = FileBB(4) | FileBB(5) | FileBB(6) | FileBB(7);
constexpr Bitboard KingFlank[8] = {
	QueenSide ^ FileBB(3), QueenSide, QueenSide, CenterFiles,
	CenterFiles, KingSide, KingSide, KingSide ^ FileBB(4)
};

// Precomputed square relationships
struct Tables
{
	Bitboard adjacentFiles[8];
	Bitboard forwardRanks[2][64];   // Every row in front of the square
	Bitboard forwardFile[2][64];    // The squares in front of it on its file
	Bitboard pawnAttackSpan[2][64]; // The squares in front of it on the neighbouring files
	Bitboard passedMask[2][64];     // Both: where an enemy pawn would stop a passed pawn
	int distance[64][64];
	Bitboard rookRays[64];          // Rook moves on an empty board
	Bitboard bishopRays[64];
	Bitboard between[64][64];       // Squares strictly between two squares on a line, else 0
	Bitboard line[64][64];          // The whole line through two squares, else 0

	Tables()
	{
		for (int f = 0; f < 8; ++f)
			adjacentFiles[f] = (f > 0 ? FileBB(f - 1) : 0) | (f < 7 ? FileBB(f + 1) : 0);

		for (int sq = 0; sq < 64; ++sq)
		{
			int r = Row(sq);
			forwardRanks[WHITE][sq] = r > 0 ? (1ULL << (8 * r)) - 1 : 0;
			forwardRanks[BLACK][sq] = r < 7 ? ~((1ULL << (8 * (r + 1))) - 1) : 0;
			for (int c = 0; c < 2; ++c)
			{
				forwardFile[c][sq] = forwardRanks[c][sq] & FileBB(Col(sq));
				pawnAttackSpan[c][sq] = forwardRanks[c][sq] & adjacentFiles[Col(sq)];
				passedMask[c][sq] = forwardFile[c][sq] | pawnAttackSpan[c][sq];
			}
			for (int s2 = 0; s2 < 64; ++s2)
			{
				distance[sq][s2] = std::max(std::abs(Row(sq) - Row(s2)), std::abs(Col(sq) - Col(s2)));
				between[sq][s2] = 0;
				line[sq][s2] = 0;
			}
		}

		// Walk the 8 directions from every square
		const int dirs[8][2] = { {1,0}, {-1,0}, {0,1}, {0,-1}, {1,1}, {1,-1}, {-1,1}, {-1,-1} };
		for (int sq = 0; sq < 64; ++sq)
		{
			rookRays[sq] = bishopRays[sq] = 0;
			for (int d = 0; d < 8; ++d)
			{
				int dr = dirs[d][0], dc = dirs[d][1];
				// The full line through sq in this direction (both ways)
				Bitboard full = 1ULL << sq;
				for (int k = 1; k < 8; ++k)
				{
					int r = Row(sq) + dr * k, c = Col(sq) + dc * k;
					if (r < 0 || r > 7 || c < 0 || c > 7) break;
					full |= 1ULL << (r * 8 + c);
				}
				for (int k = 1; k < 8; ++k)
				{
					int r = Row(sq) - dr * k, c = Col(sq) - dc * k;
					if (r < 0 || r > 7 || c < 0 || c > 7) break;
					full |= 1ULL << (r * 8 + c);
				}
				Bitboard gap = 0;
				for (int k = 1; k < 8; ++k)
				{
					int r = Row(sq) + dr * k, c = Col(sq) + dc * k;
					if (r < 0 || r > 7 || c < 0 || c > 7) break;
					int to = r * 8 + c;
					if (d < 4) rookRays[sq] |= 1ULL << to;
					else       bishopRays[sq] |= 1ULL << to;
					between[sq][to] = gap;
					line[sq][to] = full;
					gap |= 1ULL << to;
				}
			}
		}
	}
};

const Tables T;

struct PawnEntry;

// Everything the terms share
struct EvalInfo
{
	PawnEntry* pawnEntry; // This position's pawn table entry
	const BitboardBoard* board;
	const Square* mailbox;
	Bitboard pawns[2];
	Bitboard pieces[2]; // All pieces of a color
	int kingSq[2];
	Bitboard attacked[2][7]; // [color][0] = by anything, [1 + type] = that piece type
	Bitboard attacked2[2]; // Attacked at least twice
	Bitboard mobilityArea[2];
	Bitboard kingRing[2];
	Bitboard pawnAttackSpan[2]; // Every square the color's pawns could ever attack
	Bitboard passed[2];
	Bitboard pinned[2]; // Our pieces pinned to the king
	Bitboard blockers[2]; // Pieces of either color alone between enemy slider and our king
	Bitboard pawnAttacks[2]; // Sqaures the colors pawns attack
	Bitboard pawnDoubleAttacks[2]; // Squares two of its pawns attack

	int attackersCount[2]; // Pieces of this color attacking the enemy king
	int attackerTypes[2][4]; // by type: knight, bishop, rook, queen
	int kingAttacksCount[2]; // Attacks on squares next to the enemy king
	S score[2];
};

// Cache for the pawn structure. One per thread
struct PawnEntry
{
	Bitboard pawns[2];
	S score[2];
	Bitboard passed[2];
	Bitboard span[2];
	int kingSq[2] = { -1, -1 }; // This king square the shelter was worked our for
	S shelter[2];
};

constexpr int PAWN_TABLE_BITS = 13;
thread_local PawnEntry pawnTable[1 << PAWN_TABLE_BITS];

// Cache for the material imbalance by piece coutns
struct MaterialEntry
{
	uint64_t key = ~0ULL; // The piece counts for it. ~0 = empty. Real keys only use 40 bits
	S score[2];
};

constexpr int MATERIAL_TABLE_BITS = 10;
thread_local MaterialEntry materialTable[1 << MATERIAL_TABLE_BITS];

inline Bitboard Attacked(const EvalInfo& info, int c, int type) { return info.attacked[c][1 + type]; }
inline Bitboard PiecesOf(const EvalInfo& info, int c, int type) { return info.board->pieceBitboards[c][type]; }
inline int TypeOn(const EvalInfo& info, int sq) { return (int)info.mailbox[sq].GetPiece().GetType() - 1; }

template <int us>
S EvalPawns(EvalInfo& info)
{
	const int them = us ^ 1;
	S score;
	info.passed[us] = 0;
	info.pawnAttackSpan[us] = 0;

	Bitboard ours = info.pawns[us];
	Bitboard theirs = info.pawns[them];
	Bitboard b = ours;
	while (b)
	{
		int sq = PopLSB(b);
		int r = RelRank(us, sq);
		int f = Col(sq);
		Bitboard stopSq = Up(us, 1ULL << sq);
		bool opposed = (theirs & T.forwardFile[us][sq]) != 0;

		Bitboard neighbours = ours & T.adjacentFiles[f];
		Bitboard phalanx = neighbours & RowBB(Row(sq));
		Bitboard support = ours & Movegen::GetPawnAttacks()[them][sq]; // Our defending pawns
		bool doubled = (ours & T.forwardFile[us][sq]) != 0;
		// Passed, or a candidate. Only pawns it can capture in the way, or the pawns that would capture it
		// after a push are no more than its phalanx, or one blocker on rank 5+ that a supporter can lever
		Bitboard stoppers = theirs & T.passedMask[us][sq];
		Bitboard lever = theirs & Movegen::GetPawnAttacks()[us][sq];
		Bitboard leverPush = theirs & PawnAttacksBB(us, stopSq);
		Bitboard blocked = theirs & stopSq;
		bool passed = !doubled && (!(stoppers ^ lever)
			|| (!(stoppers ^ leverPush) && Count(phalanx) >= Count(leverPush))
			|| (stoppers == blocked && r >= 4 && (Up(us, support) & ~(theirs | PawnDoubleAttacksBB(them, theirs)))));

		// Backward pawn. No pawn of ours beside or behind and its stop square
		// is controlled or blocked by an enemy pawn
		bool backward = !(neighbours & ~T.forwardRanks[us][sq]) && ((PawnAttacksBB(them, theirs) | theirs) & stopSq);

		// Only pawns that can still advance threaten the squares in front of them
		if (!backward && !blocked)
			info.pawnAttackSpan[us] |= T.pawnAttackSpan[us][sq];

		if (phalanx) score += Phalanx[r];
		if (support) score += Supported[r];

		if (!neighbours) score += Isolated;
		else if (backward) score += Backward;

		// Isolated or backward on a half open file is easy target for rooks
		if (!opposed && (!neighbours || backward))
			score += WeakUnopposed;

		// Blocked by enemy pawn
		if (theirs & stopSq) score += BlockedPawn[r];

		if (doubled) score += Doubled;

		// Opposed connected pawns are worth less, two supporters more
		if ((support | phalanx) && opposed) score += ConnectedOpposed[r];
		if (support & (support - 1)) score += Supported2;

		// Our pawn right behind it and nothing defending it
		if (!support && (ours & Down(us, 1ULL << sq))) score += DoubledBehind;

		if (passed)
		{
			info.passed[us] |= 1ULL << sq;
			score += PassedRank[r];
		}
	}
	return score;
}

// Endgame scale factor (64 is normal). Drawish material gets its endgame score scaled down
int ScaleFactor(const EvalInfo& info, int egScore)
{
	int strong = egScore >= 0 ? WHITE : BLACK;
	int weak = strong ^ 1;
	auto npm = [&](int c)
	{
		return 320 * Count(PiecesOf(info, c, KNIGHT)) + 330 * Count(PiecesOf(info, c, BISHOP))
			+ 500 * Count(PiecesOf(info, c, ROOK)) + 900 * Count(PiecesOf(info, c, QUEEN));
	};
	int npmStrong = npm(strong);
	int npmWeak = npm(weak);
	int strongPawns = Count(info.pawns[strong]);

	// No pawns and at most a minor piece ahead is hard or impossible to win
	if (!strongPawns && npmStrong - npmWeak <= 330)
		return npmStrong < 500 ? 0 : (npmWeak <= 330 ? 4 : 14);
	// Can't get mate with 2 knights
	if (!strongPawns && npmStrong == 640 && Count(PiecesOf(info, strong, KNIGHT)) == 2)
		return 0;
	// One pawn and a minor piece ahead
	if (strongPawns == 1 && npmStrong - npmWeak <= 330)
		return 48;

	// Opposite colored bishops
	Bitboard wb = PiecesOf(info, WHITE, BISHOP);
	Bitboard bb = PiecesOf(info, BLACK, BISHOP);
	if (Count(wb) == 1 && Count(bb) == 1 && (bool(wb & LightSquares) != bool(bb & LightSquares)))
	{
		if (npm(WHITE) == 330 && npm(BLACK) == 330)
			return 18 + 4 * Count(info.passed[strong]);
		return 22 + 3 * Count(info.pieces[strong]);
	}

	// Rook endgame where the strong side's extra pawn is on a flank
	// and the weak king guards its pawns
	if (npm(WHITE) == 500 && npm(BLACK) == 500
		&& strongPawns - Count(info.pawns[weak]) <= 1
		&& bool(KingSide & info.pawns[strong]) != bool(QueenSide & info.pawns[strong])
		&& (Movegen::GetKingAttacks()[info.kingSq[weak]] & info.pawns[weak]))
		return 36;

	// Only one queen on the board so the side without it can hold with enough minor pieces
	Bitboard queens = PiecesOf(info, WHITE, QUEEN) | PiecesOf(info, BLACK, QUEEN);
	if (Count(queens) == 1)
	{
		int other = (PiecesOf(info, WHITE, QUEEN) ? BLACK : WHITE);
		return 37 + 3 * (Count(PiecesOf(info, other, BISHOP)) + Count(PiecesOf(info, other, KNIGHT)));
	}

	// Fewer pawns = more drawish
	return std::min(64, 36 + 7 * strongPawns);
}

template <int us>
void Init(EvalInfo& info)
{
	const int them = us ^ 1;
	const Bitboard occ = info.board->occupied;

	Bitboard pawnAttacks = info.pawnAttacks[us];
	Bitboard kingAttacks = Movegen::GetKingAttacks()[info.kingSq[us]];
	for (int i = 0; i < 7; ++i)
		info.attacked[us][i] = 0;
	info.attacked[us][1 + PAWN] = pawnAttacks;
	info.attacked[us][1 + KING] = kingAttacks;
	info.attacked[us][0] = pawnAttacks | kingAttacks;
	info.attacked2[us] = (pawnAttacks & kingAttacks) | info.pawnDoubleAttacks[us];

	// Mobility counts squares that are worth going to
	Bitboard lowRanks = RelRankBB(us, 1) | RelRankBB(us, 2);
	Bitboard stuckPawns = info.pawns[us] & (Down(us, occ) | lowRanks);

	// Pieces pinned to the king can only move along the pin

	const int ks = info.kingSq[us];
	Bitboard snipers = (T.rookRays[ks] & (PiecesOf(info, them, ROOK) | PiecesOf(info, them, QUEEN)))
		| (T.bishopRays[ks] & (PiecesOf(info, them, BISHOP) | PiecesOf(info, them, QUEEN)));
	info.pinned[us] = 0;
	info.blockers[us] = 0;
	while (snipers)
	{
		Bitboard b = T.between[ks][PopLSB(snipers)] & occ;

		if (b && !(b & (b - 1)))
		{
			info.blockers[us] |= b;
			if (b & info.pieces[us])
				info.pinned[us] |= b;
		}
	}

	info.mobilityArea[us] = ~(stuckPawns |
		PiecesOf(info, us, KING) | PiecesOf(info, us, QUEEN) |
		info.pinned[us] | info.pawnAttacks[them]);

	// King ring, 3x3 box around king
	int ringSq = std::clamp(Row(ks), 1, 6) * 8 + std::clamp(Col(ks), 1, 6);
	info.kingRing[us] = (Movegen::GetKingAttacks()[ringSq] | (1ULL << ringSq)) & ~info.pawnDoubleAttacks[us];

	// Enemy pawns attacking our king ring count as attackers
	info.attackersCount[them] = Count(info.kingRing[us] & info.pawnAttacks[them]);
	info.kingAttacksCount[them] = 0;
	for (int i = 0; i < 4; ++i)
		info.attackerTypes[them][i] = 0;
}

// One piece type per call. Type is a template so the compiler makes a separate copy for each type
// Reduces branching
template <int us, int type>
S EvalPiecesOf(EvalInfo& info)
{
	const int them = us ^ 1;
	const BitboardBoard& board = *info.board;
	const Bitboard occ = board.occupied;
	const Bitboard queens = PiecesOf(info, WHITE, QUEEN) | PiecesOf(info, BLACK, QUEEN);
	const Bitboard allPawns = info.pawns[WHITE] | info.pawns[BLACK];
	S score;

	// Outposts
	Bitboard outpostRanks = RelRankBB(us, 3) | RelRankBB(us, 4) | RelRankBB(us, 5);
	Bitboard outposts = outpostRanks & Attacked(info, us, PAWN) & ~info.pawnAttackSpan[them];

	Bitboard b = PiecesOf(info, us, type);
	while (b)
	{
		int sq = PopLSB(b);
		Bitboard sqBB = 1ULL << sq;

		Bitboard att;
		if (type == KNIGHT) att = Movegen::GetKnightAttacks()[sq];
		else if (type == BISHOP) att = Movegen::BishopAttacks(sq, occ ^ queens); // Sees through queens
		else if (type == ROOK) att = Movegen::RookAttacks(sq, occ ^ queens ^ PiecesOf(info, us, ROOK));
		else att = Movegen::RookAttacks(sq, occ) | Movegen::BishopAttacks(sq, occ);

		if (info.pinned[us] & sqBB)
			att &= T.line[info.kingSq[us]][sq];

		info.attacked2[us] |= info.attacked[us][0] & att;
		info.attacked[us][1 + type] |= att;
		info.attacked[us][0] |= att;

		if (att & info.kingRing[them])
		{
			info.attackersCount[us]++;
			info.attackerTypes[us][type - KNIGHT]++;
			info.kingAttacksCount[us] += Count(att & Movegen::GetKingAttacks()[info.kingSq[them]]);
		}

		int mobility = Count(att & info.mobilityArea[us]);
		if (type == KNIGHT || type == BISHOP)
		{
			if (type == KNIGHT) score += MobilityKnight[mobility];
			else score += MobilityBishop[mobility];

			if (sqBB & outposts)
			{
				if (type == KNIGHT) score += KnightOutpost;
				else score += BishopOutpost;
			}
			else if (type == KNIGHT && (att & outposts & ~info.pieces[us]))
				score += ReachableOutpost;

			// Shielded by a pawn right in front of it
			if (Down(us, allPawns) & sqBB)
				score += MinorBehindPawn;

			int kingDist = T.distance[sq][info.kingSq[us]];
			if (type == KNIGHT) score += KnightKingDistance * kingDist;
			else score += BishopKingDistance * kingDist;

			if (type == BISHOP)
			{
				// Our pawns on the bishops color = bad
				Bitboard sameColor = (sqBB & LightSquares) ? LightSquares : ~LightSquares;
				int n = Count(info.pawns[us] & sameColor);
				score += BishopPawns * n;

				// Controls both center squares of a long diagonal
				if (Count(Movegen::BishopAttacks(sq, allPawns) & Center) > 1)
				{
					score += BishopLongDiagonal;
				}
			}
		}
		else if (type == ROOK)
		{
			score += MobilityRook[mobility];
			Bitboard file = FileBB(Col(sq));
			if (!(info.pawns[us] & file))
			{
				if (!(info.pawns[them] & file)) score += RookOpenFile;
				else score += RookSemiOpenFile;
			}
			if (file & queens) score += RookOnQueenFile;

			// Shut in by own king, which can't castle
			if (mobility <= 3)
			{
				int kingFile = Col(info.kingSq[us]);
				if ((kingFile < 4) == (Col(sq) < kingFile))
				{
					bool canCastle = us == WHITE
						? (GameState::whiteCastlingRights[0] || GameState::whiteCastlingRights[1])
						: (GameState::blackCastlingRights[0] || GameState::blackCastlingRights[1]);
					int n = canCastle ? 1 : 2;
					score += TrappedRook * n;
				}
			}
		}
		else
		{
			score += MobilityQueen[mobility];

			// An enemy rook or bishop with only one piece between it and the queen is a pin or discovered attack
			Bitboard snipers = (T.rookRays[sq] & PiecesOf(info, them, ROOK)) | (T.bishopRays[sq] & PiecesOf(info, them, BISHOP));
			while (snipers)
			{
				Bitboard between = T.between[sq][PopLSB(snipers)] & occ;
				if (between && !(between & (between - 1)))
				{
					score += WeakQueen;
					break;
				}
			}
		}
	}
	return score;
}

template <int us>
S EvalPieces(EvalInfo& info)
{
	S score = EvalPiecesOf<us, KNIGHT>(info);
	score += EvalPiecesOf<us, BISHOP>(info);
	score += EvalPiecesOf<us, ROOK>(info);
	score += EvalPiecesOf<us, QUEEN>(info);
	return score;
}

template <int us>
S KingShelter(const EvalInfo& info)
{
	const int them = us ^ 1;
	const int ks = info.kingSq[us];
	S score;

	// Shelter and storm on the king's files and the two adjacent
	Bitboard notBehind = ~T.forwardRanks[them][ks];
	// Our pawns on the king's rank or in front
	Bitboard ourPawns = info.pawns[us] & notBehind;
	Bitboard theirPawns = info.pawns[them] & notBehind;
	int center = std::clamp(Col(ks), 1, 6);
	for (int file = center - 1; file <= center + 1; ++file)
	{
		Bitboard ours = ourPawns & FileBB(file);
		Bitboard theirs = theirPawns & FileBB(file);

		// The pawn closest to our side of the board
		int ourRank = ours ? RelRank(us, us == WHITE ? MSB(ours) : LSB(ours)) : 0;
		int theirRank = theirs ? RelRank(us, us == WHITE ? MSB(theirs) : LSB(theirs)) : 0;
		int e = std::min(file, 7 - file);

		score += Shelter[e][ourRank];

		if (ourRank && ourRank == theirRank - 1) score += BlockedStorm[theirRank];
		else score += Storm[e][theirRank];
	}

	int ourOpen = !(info.pawns[us] & FileBB(Col(ks)));
	int theirOpen = !(info.pawns[them] & FileBB(Col(ks)));
	score += KingOnFile[ourOpen][theirOpen];

	// In the endgame, the king should be near its pawns
	int minPawnDist = 0;
	if (info.pawns[us])
	{
		minPawnDist = 8;
		Bitboard p = info.pawns[us];
		while (p && minPawnDist > 1)
			minPawnDist = std::min(minPawnDist, T.distance[ks][PopLSB(p)]);
	}
	score += KingPawnDistance * minPawnDist;

	Bitboard flank = KingFlank[Col(ks)];
	if (!((info.pawns[WHITE] | info.pawns[BLACK]) & flank))
		score += PawnlessFlank;

	return score;
}

// Our kings eval. Considers pawn shelter, enemy pawn storm, open files, 
// and the number of attacking pieces
template <int us>
S EvalKing(EvalInfo& info)
{
	const int them = us ^ 1;
	const BitboardBoard& board = *info.board;
	const int ks = info.kingSq[us];
	const Bitboard occ = board.occupied;

	PawnEntry& pe = *info.pawnEntry;
	if (pe.kingSq[us] != ks)
	{
		pe.kingSq[us] = ks;
		pe.shelter[us] = KingShelter<us>(info);
	}
	S score = pe.shelter[us];

	Bitboard flank = KingFlank[Col(ks)];

	// Enemy attacks our half of the board near the king
	Bitboard camp = ~(RelRankBB(us, 5) | RelRankBB(us, 6) | RelRankBB(us, 7));
	Bitboard flankAttacked = info.attacked[them][0] & flank & camp;
	int flankAttacks = Count(flankAttacked) + Count(flankAttacked & info.attacked2[them]);
	score += FlankAttacks * flankAttacks;

	// King danger, calculated by a count of the attack squared, so a big attack costs more
	// than 2 small ones
	Bitboard weak = info.attacked[them][0] & ~info.attacked2[us]
		& (~info.attacked[us][0] | Attacked(info, us, KING) | Attacked(info, us, QUEEN));
	Bitboard safe = ~info.pieces[them] & (~info.attacked[us][0] | (weak & info.attacked2[them]));

	Bitboard ourQueens = PiecesOf(info, us, QUEEN);
	Bitboard rookLines = Movegen::RookAttacks(ks, occ ^ ourQueens);
	Bitboard bishopLines = Movegen::BishopAttacks(ks, occ ^ ourQueens);
	Bitboard rookChecks = rookLines & Attacked(info, them, ROOK) & safe;
	Bitboard queenChecks = (rookLines | bishopLines) & Attacked(info, them, QUEEN) & safe
		& ~Attacked(info, us, QUEEN) & ~rookChecks;
	Bitboard bishopChecks = bishopLines & Attacked(info, them, BISHOP) & safe & ~queenChecks;
	Bitboard knightChecks = Movegen::GetKnightAttacks()[ks] & Attacked(info, them, KNIGHT);
	Bitboard unsafeChecks = (rookLines & Attacked(info, them, ROOK) & ~safe)
		| (bishopLines & Attacked(info, them, BISHOP) & ~safe)
		| (knightChecks & ~safe);
	int f[18] =
	{
		info.attackerTypes[them][0],
		info.attackerTypes[them][1],
		info.attackerTypes[them][2],
		info.attackerTypes[them][3],
		info.kingAttacksCount[them],
		Count(info.kingRing[us] & weak),
		Count(knightChecks & safe),
		Count(bishopChecks),
		Count(rookChecks),
		Count(queenChecks),
		Count(unsafeChecks),
		PiecesOf(info, them, QUEEN) ? 0 : 1,
		flankAttacks,
		1,
		Count(info.blockers[us]),
		flankAttacks* flankAttacks / 8,
		Count(info.attacked[us][0] & flank & camp), // Our own attacks there defend
		score.mg() / 8 // Shelter
	};
	bool on = info.attackersCount[them] > 1 - Count(PiecesOf(info, them, QUEEN));

	if (on)
	{
		int mg = 0;
		int eg = 0;
		for (int i = 0; i < 18; ++i)
		{
			mg += Danger[i].mg() * f[i];
			eg += Danger[i].eg() * f[i];
		}
		// The attacker gets the bonus (mg grows with the square of the attack)
		info.score[them] += S(std::max(mg, 0) * std::max(mg, 0) / 720, std::max(eg, 0) / 20);
	}

	return score;
}

// Enemy pieces we attack
template <int us>
S EvalThreats(EvalInfo& info)
{
	const int them = us ^ 1;
	const BitboardBoard& board = *info.board;
	S score;

	Bitboard nonPawnEnemies = info.pieces[them] & ~info.pawns[them];
	Bitboard stronglyProtected = Attacked(info, them, PAWN) | (info.attacked2[them] & ~info.attacked2[us]);
	Bitboard defended = nonPawnEnemies & stronglyProtected;
	Bitboard weak = info.pieces[them] & ~stronglyProtected & info.attacked[us][0];

	if (defended | weak)
	{
		Bitboard b = (defended | weak) & (Attacked(info, us, KNIGHT) | Attacked(info, us, BISHOP));
		while (b)
		{
			int type = TypeOn(info, PopLSB(b));
			score += ThreatByMinor[type];
		}
		b = weak & Attacked(info, us, ROOK);
		while (b)
		{
			int type = TypeOn(info, PopLSB(b));
			score += ThreatByRook[type];
		}
		if (weak & Attacked(info, us, KING)) score += ThreatByKing;

		b = ~info.attacked[them][0] | (nonPawnEnemies & info.attacked2[us]);
		int n = Count(weak & b);
		score += Hanging * n;
		n = Count(weak & Attacked(info, them, QUEEN));
		score += WeakQueenProtection * n;
	}

	// Squares both sides attack where the enemy isn't strongly protected
	int n = Count(info.attacked[them][0] & ~stronglyProtected & info.attacked[us][0]);
	score += RestrictedPiece * n;

	// Our safe pawns attacking enemy pieces
	Bitboard safe = ~info.attacked[them][0] | info.attacked[us][0];
	n = Count(PawnAttacksBB(us, info.pawns[us] & safe) & nonPawnEnemies);
	score += ThreatBySafePawn * n;

	// Pawn pushes that would attack an enemy piece
	Bitboard push = Up(us, info.pawns[us]) & ~board.occupied;
	push |= Up(us, push & RelRankBB(us, 2)) & ~board.occupied;
	push &= ~Attacked(info, them, PAWN) & safe;
	n = Count(PawnAttacksBB(us, push) & nonPawnEnemies);
	score += ThreatByPawnPush * n;

	// Safe squares where our pieces could attack the enemy queen
	Bitboard theirQueens = PiecesOf(info, them, QUEEN);
	if (Count(theirQueens) == 1)
	{
		int qs = LSB(theirQueens);
		int imbalance = (Count(PiecesOf(info, us, QUEEN)) == 0) ? 2 : 1;
		Bitboard safeSq = info.mobilityArea[us] & ~info.pawns[us] & ~stronglyProtected;

		n = Count(Attacked(info, us, KNIGHT) & Movegen::GetKnightAttacks()[qs] & safeSq) * imbalance;
		score += KnightOnQueen * n;

		Bitboard b = (Attacked(info, us, BISHOP) & Movegen::BishopAttacks(qs, board.occupied)) |
			(Attacked(info, us, ROOK) & Movegen::RookAttacks(qs, board.occupied));
		n = Count(b & safeSq & info.attacked2[us]) * imbalance;
		score += SliderOnQueen * n;
 	}

	if (IsWhite(GameState::currentPlayer) == (us == WHITE))
	{
		Bitboard minors = PiecesOf(info, them, KNIGHT) | PiecesOf(info, them, BISHOP);
		Bitboard majors = PiecesOf(info, them, ROOK) | PiecesOf(info, them, QUEEN);
		Bitboard winnable = ((minors | majors) & info.attacked[us][0] & ~info.attacked[them][0])
			| ((minors | majors) & Attacked(info, us, PAWN))
			| (majors & (Attacked(info, us, KNIGHT) | Attacked(info, us, BISHOP)))
			| (PiecesOf(info, them, QUEEN) &
			   Attacked(info, us, ROOK));
		score += ThreatSideToMove * Count(winnable);
	}

	return score;
}

template <int us>
S EvalPassed(EvalInfo& info)
{
	const int them = us ^ 1;
	const Bitboard occ = info.board->occupied;
	S score;

	Bitboard b = info.passed[us];

	// A passer blocked by a pawn only counts if one of our pawns can come up beside it
	Bitboard blockedPassers = b & Down(us, info.pawns[them]);
	if (blockedPassers)
	{
		Bitboard helpers = Up(us, info.pawns[us]) & ~info.pieces[them] & (~info.attacked2[them] | info.attacked[us][0]);
		Bitboard stuck = blockedPassers & ~((helpers & ~FileABB) >> 1) & ~((helpers & ~FileHBB) << 1);
		b &= ~stuck;
		while (stuck)
			score -= PassedRank[RelRank(us, PopLSB(stuck))];
	}

	const Bitboard heavies = PiecesOf(info, WHITE, ROOK) | PiecesOf(info, BLACK, ROOK)
		| PiecesOf(info, WHITE, QUEEN) | PiecesOf(info, BLACK, QUEEN);

	while (b)
	{
		int sq = PopLSB(b);
		int r = RelRank(us, sq);
		if (r < 3) continue;

		int blockSq = us == WHITE ? sq - 8 : sq + 8;
		int theirDist = std::min(T.distance[info.kingSq[them]][blockSq], 5);
		int ourDist = std::min(T.distance[info.kingSq[us]][blockSq], 5);
		
		score += PassedTheirKing[r] * theirDist;
		score += PassedOurKing[r] * ourDist;

		if (!(occ & (1ULL << blockSq)))
		{
			// Their rook or queen behind it on the file makes the whole way unsafe. Ours defends
			Bitboard behind = T.forwardFile[them][sq] & heavies;
			Bitboard unsafe = T.passedMask[us][sq];
			if (behind & info.pieces[them])
				score += PassedHeavyBehind[r];
			else
				unsafe &= info.attacked[them][0] | info.pieces[them];
			if (!unsafe)
				score += PassedSpanFree[r];
			if ((behind & info.pieces[us]) || (info.attacked[us][0] & (1ULL << blockSq)))
				score += PassedDefendedBlock[r];
		}

		if (occ & (1ULL << blockSq))
			score += PassedBlocked[r];
		else
		{
			Bitboard path = T.forwardFile[us][sq];
			Bitboard unsafe = path & (info.attacked[them][0] | info.pieces[them]);
			if (!unsafe) score += PassedFreePath[r];
			else if (!(unsafe & (1ULL << blockSq))) score += PassedSafeStop[r];
		}
	}
	return score;
}

// Safe squares behind our pawn chain in the center.
// Worth more with more pieces on the board
template <int us>
S EvalSpace(EvalInfo& info, int phase, int blockedPawns)
{
	const int them = us ^ 1;
	if (phase < 18)
		return S();

	Bitboard spaceMask = CenterFiles & (RelRankBB(us, 1) | RelRankBB(us, 2) | RelRankBB(us, 3));
	Bitboard safe = spaceMask & ~info.pawns[us] & ~Attacked(info, them, PAWN);
	Bitboard behind = info.pawns[us];
	behind |= Down(us, behind);
	behind |= Down(us, Down(us, behind));

	int bonus = Count(safe) + Count(behind & safe & ~info.attacked[them][0]);
	int weight = Count(info.pieces[us]) - 3 + std::min(blockedPawns, 9);
	int n = bonus * weight * weight / 256;

	return Space * n;
}

Bitboard BetweenBB(int a, int b) { return T.between[a][b]; }

int Eval(Color player, const Engine* engine)
{
	const BitboardBoard& board = engine->GetBitboardBoard();
	EvalInfo info;
	info.board = &board;
	info.mailbox = engine->GetBoard();
	for (int c = 0; c < 2; ++c)
	{
		info.pawns[c] = board.pieceBitboards[c][PAWN];
		info.pieces[c] = board.allPieces[c];
		info.kingSq[c] = LSB(board.pieceBitboards[c][KING]);
		info.passed[c] = 0;
		info.score[c] = S();
		info.pawnAttacks[c] = PawnAttacksBB(c, info.pawns[c]);
		info.pawnDoubleAttacks[c] = PawnDoubleAttacksBB(c, info.pawns[c]);
	}

	// Material and PST. Phase counts the pieces left from 24-0
	for (int c = 0; c < 2; ++c)
		info.score[c] += S(board.psqMg[c], board.psqEg[c]);
	int phase = std::min(board.phase, 24);

	// Pawn structure depends on the pawns so get it from cache if possible
	uint64_t hash = (info.pawns[WHITE] ^ (info.pawns[BLACK] * 0x9E3779B97F4A7C15ULL)) * 0xD6E8FEB86659FD93ULL;
	PawnEntry& entry = pawnTable[hash >> (64 - PAWN_TABLE_BITS)];
	info.pawnEntry = &entry;
	// Update if outdated
	if (entry.pawns[WHITE] != info.pawns[WHITE] || entry.pawns[BLACK] != info.pawns[BLACK])
	{
		entry.pawns[WHITE] = info.pawns[WHITE];
		entry.pawns[BLACK] = info.pawns[BLACK];
		entry.kingSq[WHITE] = entry.kingSq[BLACK] = -1;
		entry.score[WHITE] = EvalPawns<WHITE>(info);
		entry.score[BLACK] = EvalPawns<BLACK>(info);
		for (int us = 0; us < 2; ++us)
		{
			entry.passed[us] = info.passed[us];
			entry.span[us] = info.pawnAttackSpan[us];
		}
	}
	// Get actual cached values
	for (int us = 0; us < 2; ++us)
	{
		info.score[us] += entry.score[us];
		info.passed[us] = entry.passed[us];
		info.pawnAttackSpan[us] = entry.span[us];
	}

	// Material imbalance: a weight for every pair of piece types
	uint64_t materialKey = 0;
	for (int c = 0; c < 2; ++c)
		for (int type = PAWN; type <= QUEEN; ++type)
			materialKey = (materialKey << 4) | Count(board.pieceBitboards[c][type]);

	MaterialEntry& material = materialTable[(materialKey * 0x9E3779B97F4A7C15ULL) >> (64 - MATERIAL_TABLE_BITS)];
	if (material.key != materialKey)
	{
		material.key = materialKey;
		// pieceCount[c][0] is 1 is c has the bishop pair, then come c's pawns, knights, bishop, rooks, and queens
		int pieceCount[2][6];
		for (int c = 0; c < 2; ++c)
		{
			pieceCount[c][0] = Count(board.pieceBitboards[c][BISHOP]) >= 2;
			for (int type = PAWN; type <= QUEEN; ++type)
			{
				pieceCount[c][1 + type] = Count(board.pieceBitboards[c][type]);
			}
		}
		for (int us = 0; us < 2; ++us)
		{
			const int them = us ^ 1;

			int mg = 0;
			int eg = 0; // Separate ints bc the sum can get too big for half an int before / 16
			for (int i = 0; i < 6; ++i)
			{
				if (!pieceCount[us][i])
					continue;

				// Our type i with each of our types up to i, and with each of their types below i
				for (int j = 0; j <= i; ++j)
				{
					int k = pieceCount[us][i] * pieceCount[us][j];
					mg += ImbalanceOurs[i][j].mg() * k;
					eg += ImbalanceOurs[i][j].eg() * k;
				}
				for (int j = 0; j < i; ++j)
				{
					int k = pieceCount[us][i] * pieceCount[them][j];
					mg += ImbalanceTheirs[i][j].mg() * k;
					eg += ImbalanceTheirs[i][j].eg() * k;

				}
			}
			material.score[us] = S(mg / 16, eg / 16);
		}

	}

	info.score[WHITE] += material.score[WHITE];
	info.score[BLACK] += material.score[BLACK];

	Init<WHITE>(info);
	Init<BLACK>(info);

	info.score[WHITE] += EvalPieces<WHITE>(info);
	info.score[BLACK] += EvalPieces<BLACK>(info);

	info.score[WHITE] += EvalKing<WHITE>(info);
	info.score[BLACK] += EvalKing<BLACK>(info);

	info.score[WHITE] += EvalThreats<WHITE>(info);
	info.score[BLACK] += EvalThreats<BLACK>(info);

	info.score[WHITE] += EvalPassed<WHITE>(info);
	info.score[BLACK] += EvalPassed<BLACK>(info);

	int blockedPawns = Count(info.pawns[WHITE] & Down(WHITE, info.pawns[BLACK]))
		+ Count(info.pawns[BLACK] & Down(BLACK, info.pawns[WHITE]));
	info.score[WHITE] += EvalSpace<WHITE>(info, phase, blockedPawns);
	info.score[BLACK] += EvalSpace<BLACK>(info, phase, blockedPawns);

	// Small bonus for STM
	info.score[IsWhite(GameState::currentPlayer) ? WHITE : BLACK] += Tempo;

	S total = info.score[WHITE] - info.score[BLACK];
	int totalMg = total.mg();
	int totalEg = total.eg();

	// How likely the side ahead in the endgame can still win
	const int wk = info.kingSq[WHITE];
	const int bk = info.kingSq[BLACK];
	const Bitboard allPawns = info.pawns[WHITE] | info.pawns[BLACK];
	int outflanking = std::abs(Col(wk) - Col(bk)) - std::abs(Row(wk) - Row(bk));
	bool bothFlanks = (allPawns & QueenSide) && (allPawns & KingSide);
	bool infiltration = RelRank(WHITE, wk) > 3 || RelRank(BLACK, bk) > 3;
	bool noPieces = !(board.occupied & ~allPawns & ~board.pieceBitboards[WHITE][KING] &
		~board.pieceBitboards[BLACK][KING]);
	int cf[8] = {
			Count(info.passed[WHITE] | info.passed[BLACK]),
			Count(allPawns),
			outflanking,
			bothFlanks,
			infiltration,
			noPieces,
			outflanking < 0 && !bothFlanks,
			1
	};
	int complexity = 0;
	for (int i = 0; i < 8; ++i)
		complexity += Complexity[i] * cf[i];
	int sign = (totalEg > 0) - (totalEg < 0);
	totalEg += sign * std::max(complexity, -std::abs(totalEg));

	int scale = ScaleFactor(info, totalEg);
	// Blend middle and end game by phase
	int finalEval = (totalMg * phase + totalEg * (24 - phase) * scale / 64) / 24;
	return player == Color::WHITE ? finalEval : -finalEval;
}
