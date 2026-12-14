#include "bot.hpp"

#include "core/boardCalculator.hpp"
#include "core/movegen.hpp"

#include "tablebase.hpp"
#include "tune.hpp"

#include <limits>
#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <bit>
#include <Windows.h>
#undef min
#undef max
using namespace std::chrono;

// Constants for the search for SPSA tuning
TUNABLE(LMRBase, 69, 25, 150);			// LMR table: LMRBase / 100 + log(depth) * log(moves) / (LMRDivisor / 100)
TUNABLE(LMRDivisor, 248, 150, 400);
TUNABLE(LMRHistoryDiv, 7595, 4096, 16384);
TUNABLE(AspDelta, 5, 3, 30);			// First aspiration window: score += AspDelta
TUNABLE(AspScoreDiv, 8269, 3000, 20000);
TUNABLE(RazorMargin, 296, 150, 600);	// Razoring margin per ply
TUNABLE(RFPMargin, 81, 40, 160);		// Reverse futility margin per ply
TUNABLE(RFPDepth, 7, 4, 12);			// Reverse futility pruning up to this depth
TUNABLE(NMPBase, 4, 1, 4);				// Null move reduction: NMPBase + depth / NMPDepthDiv 
TUNABLE(NMPDepthDiv, 2, 2, 8);          //                      + (eval - beta) / NMPEvalDiv
TUNABLE(NMPEvalDiv, 196, 100, 400);
TUNABLE(ProbCutMargin, 176, 100, 400);  // ProbCut: how far above beta a capture has to get
TUNABLE(SEMargin, 12, 8, 32);           // Singular extension margin: SEMargin / 8 centipawns per ply
TUNABLE(DoubleExtMargin, 19, 10, 40);   // Double extension when this far below the singular beta
TUNABLE(LMPBase, 3, 1, 8);              // Late move pruning after (LMPBase + depth^2) moves (half when not improving) 
TUNABLE(LMPDepth, 8, 4, 12);            // Late move pruning up to this depth
TUNABLE(FutilityBase, 93, 50, 200);    // Futility pruning: eval + FutilityBase + FutilityMult * LMRDepth <= alpha
TUNABLE(FutilityMult, 100, 55, 220);
TUNABLE(FutilityDepth, 6, 3, 10);       // Futility pruning up to this LMRDepth
TUNABLE(SEEQuietMult, 26, 15, 60);      // SEE pruning of quiet moves: threshhold -SEEQuietMult * lmrDepth^2
TUNABLE(SEEQuietDepth, 6, 3, 10);
TUNABLE(SEECaptureMult, 93, 50, 200);  // SEE pruning of captures: threshold -SEECaptureMult * depth
TUNABLE(SEECaptureDepth, 6, 3, 10);
TUNABLE(HistBonusMult, 16, 8, 32);			  // History bonus: HistBonusMult * depth^2 + 64 * depth - 64
TUNABLE(HistBonusMax, 1502, 750, 3000);		  //    at most HistBonusMax
TUNABLE(QSDeltaMargin, 217, 100, 400);		  // Qsearch delta pruning margin
TUNABLE(NMPStaticMult, 16, 6, 32);            // Null move only when staticEval >= beta - NMPStaticMult * depth
TUNABLE(NMPStaticBase, 169, 50, 300);		  //    + NMPStaticBase - NMPStaticImp * improving
TUNABLE(NMPStaticImp, 15, 0, 50);
TUNABLE(CounterPruneDepth, 5, 2, 7);          // Countermove pruning below this lmrDepth
TUNABLE(StatEvalDiv, 841, 128, 2048);         // A new static eval -= the opponent's statScore / StatEvalDiv
TUNABLE(OppMoveCount, 11, 6, 30);             // One less reduction when the opponent tried more moves than this
TUNABLE(CaptureLMRDepth, 8, 4, 14);			  // Reduced captures get one more below this depth
TUNABLE(ContPruneMargin, 1897, 1000, 4000);	  // Countermove pruning when cont1 + cont2 + cont4 < -ContPruneMargin * depth
TUNABLE(CaptureFutilityBase, 99, 40, 200);	  // Futility for captures
TUNABLE(CaptureFutilityMult, 125, 50, 250);	  // + CaptureFutilityMult * lmrDepth + the piece + capture history / CaptureFutilityHistDiv
TUNABLE(CaptureFutilityHistDiv, 21, 8, 64);
TUNABLE(QSSEEMargin, 46, 0, 150);
TUNABLE(LMRDeeperBase, 31, 10, 80);			  // LMR search again one ply deeper when the reduced saerch beats the best score
TUNABLE(LMRDeeperMult, 5, 0, 15);             //    by LMRDeeperBase + LMRDeeperMult * reduction
TUNABLE(LMREvenDeeper, 346, 150, 700);        //    and two plies deeper when it beats alpha by this
TUNABLE(BigCutoffMargin, 64, 30, 150);        // A bigger history bonus when the best move beats beta by this
TUNABLE(EvalHistoryMult, 33, 10, 100);        // History from the static eval: -EvalHistoryMult * (last static eval + this one)
TUNABLE(FailLowMargin, 57, 20, 120);          // A fail low this far below alpha (per ply) gives the opponent's move more
TUNABLE(CheckExtensionDepth, 9, 5, 16);       // Checks get a ply more above this depth
TUNABLE(NMPStatScore, 10997, 5000, 30000);    // No null move after an opponent move with more history than this
TUNABLE(NMPVerifyDepth, 14, 8, 20);           // Verify null move cutoffs from this depth
TUNABLE(ProbCutImproving, 27, 0, 80);         // ProbCut margin this much smaller when improving
TUNABLE(InCheckProbCutMargin, 205, 100, 400); // ProbCut in check: a TT capture score at least beta + this
TUNABLE(CorrectionWeight, 16, 4, 64);         // A correction update moves an entry (depth + 1) / 256 of the way, at most this / 256
TUNABLE(NodeTMBase, 215, 150, 300);           // Time management: soft time x (NodeTMBase - NodeTMMult x the best move's share of the nodes) / 100
TUNABLE(NodeTMMult, 162, 100, 250);

constexpr int INF = std::numeric_limits<int>::max() / 4;
constexpr int MATE_VAL = 1000000;
constexpr int NO_EVAL = -99999;
constexpr int TB_WIN = MATE_VAL - 2 * MAX_PLY; // Tablebase win, above any eval but below mate

static int ScoreToTT(int score, int ply)
{
	if (score >= MATE_VAL - MAX_PLY) return score + ply;
	if (score <= -MATE_VAL + MAX_PLY) return score - ply;
	return score;
}

static int ScoreFromTT(int score, int ply)
{
	if (score >= MATE_VAL - MAX_PLY) return score - ply;
	if (score <= -MATE_VAL + MAX_PLY) return score + ply;
	return score;
}

static inline int PieceIndex(Piece p)
{
	return (IsWhite(p.GetColor()) ? 0 : 6) + (int)p.GetType() - 1;
}

// History "gravity". Idk what this does
static inline void UpdateHistory(int16_t& entry, int bonus)
{
	int v = entry;
	v += bonus - v * std::abs(bonus) / 16384;
	entry = v;
}

static inline void UpdateHistory(int& entry, int bonus)
{
	entry += bonus - entry * std::abs(bonus) / 16384;
}

// Where the pawns' correction entry is. The pawns always land on the same entry so they're mixed
// into a key like the pawn table in eval does
static inline int PawnCorrectionIndex(const BitboardBoard& board)
{
	uint64_t key = (board.pieceBitboards[0][0] ^ (board.pieceBitboards[1][0] * 0x9E3779B97F4A7C15ULL)) * 0xD6E8FEB86659FD93ULL;
	return (int)(key >> (64 - CORRECTION_BITS));
}

// The same for one color's knights, bishops, rook, queens and king
static inline int PieceCorrectionIndex(const BitboardBoard& board, int color)
{
	uint64_t key = 0;
	for (int type = 1; type < 6; ++type)
		key = (key ^ board.pieceBitboards[color][type]) * 0x9E3779B97F4A7C15ULL;
	return (int)(key >> (64 - CORRECTION_BITS));
}

bool Bot::SEE(Move move, int threshold)
{
	const int pieceValues[] = { 0, 100, 320, 330, 500, 900, 0 };

	if (IsEnPassant(move) || IsCastle(move) || GetPromotion(move) != (int)Pieces::NONE)
		return 0 >= threshold;

	int from = GetStart(move);
	int to = GetEnd(move);
	const BitboardBoard& b = engine->GetBitboardBoard();
	Piece movingPiece = engine->GetBoard()[from].GetPiece();

	// We capture and they don't recapture
	int swap = pieceValues[(int)engine->GetBoard()[to].GetPiece().GetType()] - threshold;
	if (swap < 0) return false;

	// They capture and we can't
	swap = pieceValues[(int)movingPiece.GetType()] - swap;
	if (swap <= 0) return true;

	// Get bitboard occ for pieces of a certain type
	auto getPieceOccOfType = [&](Pieces piece) { return b.pieceBitboards[0][(int)piece - 1] | b.pieceBitboards[1][(int)piece - 1]; };
	Bitboard straight = getPieceOccOfType(Pieces::ROOK) | getPieceOccOfType(Pieces::QUEEN);
	Bitboard diagonal = getPieceOccOfType(Pieces::BISHOP) | getPieceOccOfType(Pieces::QUEEN);
	// Get diagonal attackers
	auto diagonalFrom = [&](Bitboard occ) {return Movegen::BishopAttacks(to, occ); };
	// Get straight attackers
	auto straightFrom = [&](Bitboard occ) {return Movegen::RookAttacks(to, occ); };

	// Remove captured and capturing piece
	Bitboard occupied = b.occupied ^ (1ULL << from) ^ (1ULL << to);

	Bitboard attackers =
		(Movegen::GetPawnAttacks()[1][to] & b.pieceBitboards[0][(int)Pieces::PAWN - 1]) | // White pawns
		(Movegen::GetPawnAttacks()[0][to] & b.pieceBitboards[1][(int)Pieces::PAWN - 1]) | // Black pawns
		(Movegen::GetKnightAttacks()[to] & getPieceOccOfType(Pieces::KNIGHT)) |
		(Movegen::GetKingAttacks()[to] & getPieceOccOfType(Pieces::KING)) |
		(diagonalFrom(occupied) & diagonal) |
		(straightFrom(occupied) & straight);

	int side = IsWhite(movingPiece.GetColor()) ? 0 : 1;
	int result = 1; // If the side that played the move is happy with the result, swaps every time

	while (true)
	{
		side ^= 1;
		attackers &= occupied; // Drop captured pieces
		Bitboard ours = b.allPieces[side] & attackers;
		if (!ours) break; // Can't recapture so exchange is over
		result ^= 1;

		Bitboard bb;
		if ((bb = ours & b.pieceBitboards[side][(int)Pieces::PAWN - 1]))
		{
			if ((swap = pieceValues[(int)Pieces::PAWN] - swap) < result) break;
			occupied ^= bb & (~bb + 1);                   // Remove the capturing piece (lowest bit)
			attackers |= diagonalFrom(occupied) & diagonal; // A bishop/queen behind it can now join in
		}
		else if ((bb = ours & b.pieceBitboards[side][(int)Pieces::KNIGHT - 1]))
		{
			if ((swap = pieceValues[(int)Pieces::KNIGHT] - swap) < result) break;
			occupied ^= bb & (~bb + 1);
		}
		else if ((bb = ours & b.pieceBitboards[side][(int)Pieces::BISHOP - 1]))
		{
			if ((swap = pieceValues[(int)Pieces::BISHOP] - swap) < result) break;
			occupied ^= bb & (~bb + 1);
			attackers |= diagonalFrom(occupied) & diagonal;
		}
		else if ((bb = ours & b.pieceBitboards[side][(int)Pieces::ROOK - 1]))
		{
			if ((swap = pieceValues[(int)Pieces::ROOK] - swap) < result) break;
			occupied ^= bb & (~bb + 1);
			attackers |= straightFrom(occupied) & straight;
		}
		else if ((bb = ours & b.pieceBitboards[side][(int)Pieces::QUEEN - 1]))
		{
			if ((swap = pieceValues[(int)Pieces::QUEEN] - swap) < result) break;
			occupied ^= bb & (~bb + 1);
			attackers |= (diagonalFrom(occupied) & diagonal) | (straightFrom(occupied) & straight);
		}
		else // Only the king is left: it can recapture only if the other side has nothing left
			return (attackers & ~b.allPieces[side]) ? (result ^ 1) : result;
	}

	return result;
}

static Tablebase tb("res/syzygy/");
long long nodeLimit = 0; // For "go nodes". Stop after this many nodes

// Shared by search threads
static std::atomic<bool> helpersStop{ false }; // Set to true when search is done
static std::atomic<long long> helperNodes{ 0 }; // Nodes searched by helpers, for info

void Bot::ResetHelperState()
{
	helpersStop.store(false);
	helperNodes.store(0);
}

void Bot::StopHelpers()
{
	helpersStop.store(true);
}

Bot::Bot(Engine* engine, Color color)
{
	this->engine = engine;
	this->botColor = color;
	nodesSearched = 0;
	lastSearchScore = -INF;
	memset(killerMoves, 0, sizeof(killerMoves));
	memset(counterMoves, 0, sizeof(counterMoves));

	for (int i = 0; i < MAX_PLY; ++i)
		moveLists[i].clear();

	InitLMRTable();

	contHistory.assign(768 * 768, 0);
	contCorrection.assign(768 * 768, 0);
}

// Fill the LMR table. Called again from UCI when constants change
void Bot::InitLMRTable()
{
	for (int d = 0; d < 64; ++d)
		for (int m = 0; m < 64; ++m)
			// Deeper move and deeper depth = bigger reduction
			lmrTable[d][m] = (d == 0 || m == 0) ? 0 : int(LMRBase / 100.0 + std::log(d) * std::log(m) / (LMRDivisor / 100.0));
}

int PieceValue(Piece piece)
{
	switch (piece.GetType())
	{
	case Pieces::PAWN:   return 100;
	case Pieces::KNIGHT: return 300;
	case Pieces::BISHOP: return 325;
	case Pieces::ROOK:   return 500;
	case Pieces::QUEEN:  return 900;
	case Pieces::KING:   return 10000; // Not really captured, but for ordering
	default: return 0;
	}
}

// The piece type a move captures, before it's made
static Pieces CapturedBy(Engine* engine, Move move)
{
	return IsEnPassant(move) ? Pieces::PAWN : engine->GetBoard()[GetEnd(move)].GetPiece().GetType();
}

// Move ordering scores
const int captureBonus = 1000000;
const int killerBonus = 100000;

const int ttMoveScore = 10 * captureBonus; // Above every other score so TT move goes first

void Bot::ScoreMoves(const std::vector<Move>& moves, int* scores, int ply, bool onlyMVVLVA, Move ttMove)
{
	// These are the same for every move in this position
	const Square* board = engine->GetBoard();
	Color us = GameState::currentPlayer;
	Move killer1 = killerMoves[ply][0];
	Move killer2 = killerMoves[ply][1];

	Move counter = Move();
	if (ply > 0 && !MoveIsNull(previousMoves[ply]))
		counter = counterMoves[(int)us][GetStart(previousMoves[ply])][GetEnd(previousMoves[ply])];

	// Continuation history rows for the moves 1 and 2 plies ago
	SearchStackEntry* ss = &searchStack[ply + 4];
	int16_t* cont1 = nullptr;
	int16_t* cont2 = nullptr;
	int16_t* cont4 = nullptr;
	int16_t* cont6 = nullptr;
	if ((ss - 4)->pieceIndex >= 0)
		cont4 = &contHistory[((ss - 4)->pieceIndex * 64 + GetEnd((ss - 4)->move)) * 768];
	if (ply >= 2 && (ss - 6)->pieceIndex >= 0)
		cont6 = &contHistory[((ss - 6)->pieceIndex * 64 + GetEnd((ss - 6)->move)) * 768];
	if ((ss - 1)->pieceIndex >= 0)
		cont1 = &contHistory[((ss - 1)->pieceIndex * 64 + GetEnd((ss - 1)->move)) * 768];
	if ((ss - 2)->pieceIndex >= 0)
		cont2 = &contHistory[((ss - 2)->pieceIndex * 64 + GetEnd((ss - 2)->move)) * 768];

	// Squares the opponent attacks with pawns, pawns or minor pieces, and with pawns, minors or rooks, 
	// and our pieces attacked by something cheaper
	Bitboard attackedByPawns = 0;
	Bitboard attackedByMinors = 0;
	Bitboard attackedByRooks = 0;
	Bitboard threatened = 0;

	if (!onlyMVVLVA)
	{
		const BitboardBoard& bb = engine->GetBitboardBoard();
		const int c = IsWhite(us) ? 0 : 1;
		const Bitboard* theirs = bb.pieceBitboards[c ^ 1];
		const Bitboard* ours = bb.pieceBitboards[c];
		for (Bitboard p = theirs[0]; p; p &= p - 1)
			attackedByPawns |= Movegen::GetPawnAttacks()[c ^ 1][std::countr_zero(p)];
		attackedByMinors = attackedByPawns;
		for (Bitboard p = theirs[1]; p; p &= p - 1)
			attackedByMinors |= Movegen::GetKnightAttacks()[std::countr_zero(p)];
		for (Bitboard p = theirs[2]; p; p &= p - 1)
			attackedByMinors |= Movegen::BishopAttacks(std::countr_zero(p), bb.occupied);
		attackedByRooks = attackedByMinors;
		for (Bitboard p = theirs[3]; p; p &= p - 1)
			attackedByRooks |= Movegen::RookAttacks(std::countr_zero(p), bb.occupied);
		threatened = (ours[4] & attackedByRooks) | (ours[3] & attackedByMinors) | ((ours[1] | ours[2]) & attackedByPawns);
	}

	for (size_t i = 0; i < moves.size(); ++i)
	{
		Move move = moves[i];
		if (move == ttMove)
		{
			scores[i] = ttMoveScore;
			continue;
		}

		Piece moved = board[GetStart(move)].GetPiece();
		Piece captured = IsEnPassant(move) ? Piece(Pieces::PAWN, Opponent(us)) : board[GetEnd(move)].GetPiece();
		int promotion = GetPromotion(move);
		int promotionBonus = promotion == (int)Pieces::NONE ? 0 : PieceValue(Piece((Pieces)promotion, moved.GetColor())) - PieceValue(Piece(Pieces::PAWN, moved.GetColor()));

		// MVV LVA
		if (captured.GetType() != Pieces::NONE)
		{
			int capScore = PieceValue(captured) * 16 - PieceValue(moved) + promotionBonus
				+ captureHistory[PieceIndex(moved)][GetEnd(move)][(int)captured.GetType() - 1] / 8;

			// Good captures can lose a little by SEE, so a bishop for a knight is one
			scores[i] = (onlyMVVLVA || SEE(move, -capScore / 32)) ? captureBonus + capScore : -captureBonus + capScore;
			continue;
		}

		if (promotionBonus > 0) { scores[i] = captureBonus - 1 + promotionBonus; continue; }
		if (onlyMVVLVA) { scores[i] = 0;				 continue; }
		if (move == killer1) { scores[i] = killerBonus;		 continue; }
		if (move == killer2) { scores[i] = killerBonus - 100; continue; }
		if (move == counter) { scores[i] = killerBonus - 200; continue; } // Slightly below killer moves

		int score = QuietHistory(PieceIndex(moved), move, ss->threats);

		int current = PieceIndex(moved) * 64 + GetEnd(move);
		if (cont1) score += 2 * cont1[current]; // The opponents last move says the most
		if (cont2) score += cont2[current];
		if (cont4) score += cont4[current];
		if (cont6) score += cont6[current];

		// A piece attacked by something cheaper that moves where that can't take it
		Bitboard fromBB = 1ULL << GetStart(move), toBB = 1ULL << GetEnd(move);
		if (threatened & fromBB)
		{
			Pieces type = moved.GetType();
			score += type == Pieces::QUEEN && !(toBB & attackedByRooks) ? 30000
				: type == Pieces::ROOK && !(toBB & attackedByMinors) ? 15000
				: !(toBB & attackedByPawns) ? 9000 : 0;
		}

		if (engine->GivesCheck(move))
			score += 10000;

		scores[i] = score;
	}
}

// The first moves are picked one at a time, then the rest is sorted
// Picking is cheaper when a cutoff or pruning ends the node after a few moves
constexpr size_t PickBeforeSort = 6;

static void SortMoves(std::vector<Move>& moves, int* scores, size_t from)
{
	size_t n = moves.size();
	for (size_t a = from + 1; a < n; ++a)
	{
		int s = scores[a];
		Move m = moves[a];
		size_t j = a;
		while (j > from && scores[j - 1] < s)
		{
			scores[j] = scores[j - 1];
			moves[j] = moves[j - 1];
			j--;
		}
		scores[j] = s;
		moves[j] = m;
	}
}


static void PickMove(std::vector<Move>& moves, int* scores, size_t i)
{
	size_t n = moves.size();
	if (i >= n || i > PickBeforeSort)
		return; // After in order
	if (i == PickBeforeSort)
	{
		SortMoves(moves, scores, i);
		return;
	}

	size_t best = i;
	for (size_t j = i + 1; j < n; ++j)
		if (scores[j] > scores[best])
			best = j;

	// Bring it to index i. The moves before it shift back by one, so moves with equal
	// scores keep their order (the same order sorting the whole list gives)
	Move bestMove = moves[best];
	int bestScore = scores[best];
	for (size_t j = best; j > i; --j)
	{
		moves[j] = moves[j - 1];
		scores[j] = scores[j - 1];
	}
	moves[i] = bestMove;
	scores[i] = bestScore;
}

// Sorts the whole list, best first. firstMove (if it's in the list) goes to the front
void Bot::OrderMoves(std::vector<Move>& moves, int ply, bool onlyMVVLVA, Move firstMove)
{
	int scores[MAX_MOVES];
	ScoreMoves(moves, scores, ply, onlyMVVLVA, firstMove);
	SortMoves(moves, scores, 0);
}

// In check, a move by any piece but the king has to capture the checking piece or step in front
static Bitboard EvasionSquares(Engine* engine, Color us)
{
	const BitboardBoard& b = engine->GetBitboardBoard();
	const int c = IsWhite(us) ? 0 : 1;
	const Bitboard* them = b.pieceBitboards[c ^ 1];
	const int ks = engine->GetKingPosition(us);
	Bitboard checkers = (Movegen::RookAttacks(ks, b.occupied) & (them[3] | them[4]))
		| (Movegen::BishopAttacks(ks, b.occupied) & (them[2] | them[4]))
		| (Movegen::GetKnightAttacks()[ks] & them[1])
		| (Movegen::GetPawnAttacks()[c][ks] & them[0]);
	if (checkers & (checkers - 1))
		return 0;
	return checkers | BetweenBB(ks, std::countr_zero(checkers));
}

// False for a move that can't get the king out of check
static inline bool CanEvade(Move move, int kingSq, Bitboard evasionSquares)
{
	return GetStart(move) == kingSq || ((evasionSquares >> GetEnd(move)) & 1) || IsEnPassant(move);
}

static void KeepEvasions(std::vector<Move>& moves, int kingSq, Bitboard evasionSquares)
{
	size_t n = 0;
	for (Move m : moves)
		if (CanEvade(m, kingSq, evasionSquares))
			moves[n++] = m;
	moves.resize(n);
}

// Is a killer or counter move worth trying
bool Bot::IsRefutation(Move move, const MovePicker& mp)
{
	return move != mp.ttMove && Movegen::IsPseudoLegal(move, GameState::currentPlayer, engine->GetBitboardBoard())
		&& !MoveIsCapture(move, engine->GetBitboardBoard()); // Capture here is in the capture list
}

Move Bot::NextMove(MovePicker& mp)
{
	Color us = GameState::currentPlayer;
	const BitboardBoard& board = engine->GetBitboardBoard();
	std::vector<Move>& captures = moveLists[mp.ply];
	std::vector<Move>& quiets = quietLists[mp.ply];
	int* captureScores = moveScores[mp.ply];
	int* quietScores = quietMoveScores[mp.ply];

	switch (mp.stage)
	{
	case Stage::TT_MOVE:
		mp.stage = Stage::GEN_CAPTURES;
		if (Movegen::IsPseudoLegal(mp.ttMove, us, board))
			return mp.ttMove;
		[[fallthrough]]; // Avoid compiler warning
	case Stage::GEN_CAPTURES:
		Movegen::GetAllMoves(captures, us, board, engine, true, true);
		if (mp.inCheck)
			KeepEvasions(captures, mp.kingSq, mp.evasionSquares);
		ScoreMoves(captures, captureScores, mp.ply, false, mp.ttMove);
		mp.stage = Stage::GOOD_CAPTURES;
		[[fallthrough]];
	case Stage::GOOD_CAPTURES:
		while (mp.captureIndex < captures.size())
		{
			PickMove(captures, captureScores, mp.captureIndex);
			if (captureScores[mp.captureIndex] < 0)
				break; // This one and the rest lose material by SEE so come after quiets
			Move move = captures[mp.captureIndex++];
			if (move != mp.ttMove)
				return move;
		}
		mp.stage = Stage::KILLER1;
		[[fallthrough]];
	case Stage::KILLER1:
		mp.stage = Stage::KILLER2;
		if (!mp.skipQuiets && IsRefutation(mp.killer1, mp))
			return mp.killer1;
		[[fallthrough]];
	case Stage::KILLER2:
		mp.stage = Stage::COUNTER;
		if (!mp.skipQuiets && IsRefutation(mp.killer2, mp))
			return mp.killer2;
		[[fallthrough]];
	case Stage::COUNTER:
		mp.stage = Stage::GEN_QUIETS;
		if (!mp.skipQuiets && mp.counter != mp.killer1 && mp.counter != mp.killer2 && IsRefutation(mp.counter, mp))
			return mp.counter;
		[[fallthrough]];
	case Stage::GEN_QUIETS:
		if (!mp.skipQuiets)
		{
			Movegen::GetQuietMoves(quiets, us, board);
			if (mp.inCheck)
				KeepEvasions(quiets, mp.kingSq, mp.evasionSquares);
			ScoreMoves(quiets, quietScores, mp.ply, false, mp.ttMove);
		}
		mp.stage = Stage::QUIETS;
		[[fallthrough]];
	case Stage::QUIETS:
		while (!mp.skipQuiets && mp.quietIndex < quiets.size())
		{
			PickMove(quiets, quietScores, mp.quietIndex);
			Move move = quiets[mp.quietIndex++];
			// Skip the move if the earlier stages returned it
			if (move != mp.ttMove && move != mp.killer1 && move != mp.killer2 && move != mp.counter)
				return move;
		}
		mp.stage = Stage::BAD_CAPTURES;
		[[fallthrough]];
	case Stage::BAD_CAPTURES:
		while (mp.captureIndex < captures.size())
		{
			PickMove(captures, captureScores, mp.captureIndex);
			Move move = captures[mp.captureIndex++];
			if (move != mp.ttMove)
				return move;
		}
		mp.stage = Stage::DONE;
		[[fallthrough]];
	case Stage::DONE:
		break;
	}
	return Move();
}

int& Bot::CaptureHistoryEntry(Move move)
{
	Piece movingPiece = engine->GetBoard()[GetStart(move)].GetPiece();
	int capturedPiece = IsEnPassant(move) ? (int)Pieces::PAWN : (int)engine->GetBoard()[GetEnd(move)].GetPiece().GetType();
	return captureHistory[PieceIndex(movingPiece)][GetEnd(move)][capturedPiece - 1];
}

void Bot::UpdateContinuation(SearchStackEntry* ss, int piece, int to, int bonus)
{
	for (int back : { 1, 2, 4, 6 })
	{
		// In check the move answers the check, so only the last two moves explain it
		if (ss->inCheck && back > 2)
			break;
		SearchStackEntry* prev = ss - back;
		if (prev >= searchStack && prev->pieceIndex >= 0)
			UpdateHistory(contHistory[(prev->pieceIndex * 64 + GetEnd(prev->move)) * 768 + piece * 64 + to], bonus);
	}
}

static int HistoryBonus(int depth)
{
	return std::min(HistBonusMult * depth * depth + 64 * depth - 64, HistBonusMax);
}

void Bot::SetColor(Color color)
{
	this->botColor = color;
}

void Bot::Clear()
{
	for (int i = 0; i < MAX_PLY; ++i)
	{
		moveLists[i].clear();
		qMoveLists[i].clear();
	}

	nodesSearched = 0;
	quitEarly = false;
	memset(previousMoves, 0, sizeof(previousMoves));

	memset(counterMoves, 0, sizeof(counterMoves));

	tt.Clear();

	std::fill(contHistory.begin(), contHistory.end(), 0);

	memset(captureHistory, 0, sizeof(captureHistory));
}

// One UCI "info" line per finished iteration. CuteChess shows it and uses the score to adjudicate
// games. It's also a quick way to compare two builds: if they reach the same depth with the same
// node count, they ran the same search, and only the time should differ.
void Bot::PrintInfo(int depth, int score, Move rootMove)
{
	long long ms = duration_cast<milliseconds>(steady_clock::now() - startTime).count();
	long long nodes = nodesSearched + helperNodes.load(std::memory_order_relaxed); // Every thread
	long long nps = nodes * 1000 / std::max(ms, 1LL);

	std::cout << "info depth " << depth;
	if (std::abs(score) >= MATE_VAL - MAX_PLY)
	{
		// Mate scores count plies; UCI wants full moves, negative when we're the side getting mated
		int plies = MATE_VAL - std::abs(score);
		std::cout << " score mate " << (score > 0 ? (plies + 1) / 2 : -(plies / 2));
	}
	else
		std::cout << " score cp " << score;

	std::cout << " nodes " << nodes << " nps " << nps << " time " << ms
		<< " pv " << GetPV(rootMove, depth) << std::endl; // endl flushes, so the GUI sees it right away
}

// The principal variation: the root move, then the best move stored in the TT for each position
// after it. Every move is checked to be legal before it's played. The walk stops at the first
// missing entry, at a draw (so a repetition can't loop), or after maxLength moves, and then
// every move is undone again.
std::string Bot::GetPV(Move rootMove, int maxLength)
{
	std::string pv = MoveToUCI(rootMove);
	engine->MakeMove(rootMove);
	int played = 1;

	std::vector<Move> moves;
	while (played < maxLength && !engine->IsDraw())
	{
		Move move = tt.GetBestMove(engine->GetZobristKey());
		if (MoveIsNull(move))
			break;

		Color us = GameState::currentPlayer;
		Movegen::GetAllMoves(moves, us, engine->GetBitboardBoard(), engine);
		if (std::find(moves.begin(), moves.end(), move) == moves.end())
			break; // Not a move in this position

		engine->MakeMove(move);
		if (engine->InCheck(us)) // Illegal
		{
			engine->UndoMove();
			break;
		}

		pv += ' ';
		pv += MoveToUCI(move);
		++played;
	}

	while (played-- > 0)
		engine->UndoMove();

	return pv;
}

Move Bot::GetMoveUCI(int timeForMove, int softTime)
{
	timePerTurn = timeForMove;
	this->softTime = softTime;
	Move move = GetMove();
	return move;
}

void Bot::HelperSearch()
{
	// No clock, the main thread decides when to stop
	timePerTurn = -1;
	softTime = -1;
	GetMove();
}

Move Bot::GetMove()
{
	// Only main thread uses opening book, root tb probe, the single-legal-move shortcut
	Move bookMove = isHelper ? Move() : GetBookMove(engine, "res/openings.bin");
	if (!MoveIsNull(bookMove))
	{
		std::cout << "info string Using opening move" << std::endl;
		return bookMove; // Play instantly
	}

	quitEarly = false;
	memset(previousMoves, 0, sizeof(previousMoves));
	startTime = steady_clock::now();

	// Only main ages it for everyone
	if (!isHelper)
		tt.NewSearch(); // age TT entries for this root search

	// Clear killer moves before each search
	memset(killerMoves, 0, sizeof(killerMoves));

	// Decay history heuristic scores
	int* history = &historyHeuristic[0][0][0][0][0][0];
	for (size_t i = 0; i < sizeof(historyHeuristic) / sizeof(int); ++i)
		history[i] /= 2;

	// Clear search stack
	for (SearchStackEntry& se : searchStack)
	{
		se = SearchStackEntry();
		se.staticEval = NO_EVAL;   // "unknown" for the spare entries and the root
	}
	searchStack[4].threats = Threats(); // The roots, for ordering its moves

	int maxDepth = 8;
	Move bestMove = Move();
	int bestScore = -INF;
	int averageScore = -INF; // Average of the iteration scores, the newest counts double. For the aspiration window's center

	// Used for time management
	Move previousBestMove = Move();
	int previousScore = lastSearchScore;

	int sameBestMove = 0; // Iterations in a row that keep the best move
	double bestMoveChanges = 0; // New best moves at the root, each older interation counts for half as much
	int newBestMoves = 0; // New best moves at the root in this iteration
	std::vector<int> rootMoveNodes(64 * 64, 0); // Nodes each root move got in this saerch

	if (!isHelper && tb.Probeable(engine->GetBitboardBoard()))
	{
		Move tbMove = tb.GetMove(engine);
		if (!MoveIsNull(tbMove))
			return tbMove; // A null move means the probe failed: search normally instead
	}

	// Don't use up full time if only one forced move avaiable
	if (timePerTurn >= 0)
	{
		std::vector<Move> rootMoves;
		Movegen::GetAllMoves(rootMoves, botColor, engine->GetBitboardBoard(), engine);
		Move onlyMove = Move();
		int legalMoves = 0;
		for (const Move& move : rootMoves)
		{
			engine->MakeMove(move);
			bool legal = !engine->InCheck(botColor);
			engine->UndoMove();
			if (legal && ++legalMoves == 1)
				onlyMove = move;
		}
		if (legalMoves == 1)
		{
			std::cout << "info string Only one legal move" << std::endl;
			return onlyMove;
		}
	}

	if (onSearchStart)
		onSearchStart();

	for (int depth = isHelper ? 1 + helperIndex % 2 : 1; depth <= maxDepth; ++depth)
	{
		rootDepth = depth;
		bool foundLegal = false;

		Move currentBestMove = Move();
		int currentBestScore = -INF;

		std::vector<Move> moves = moveLists[0];
		Movegen::GetAllMoves(moves, botColor, engine->GetBitboardBoard(), engine);
		if (!MoveIsNull(bestMove)) // Current best move first to help with pruning
			OrderMoves(moves, 0, false, bestMove);
		else
		{
			OrderMoves(moves, 0, false);
			if (!moves.empty()) bestMove = moves[0]; // If not enough time to find move, set default after sorting
		}

		// Aspiration window
		// From depth 5, search a narrow window around last iteration score
		// Mostly lands inside so more pruning
		int delta = AspDelta;
		int windowAlpha = -INF;
		int windowBeta = INF;
		int failedHigh = 0; // Fail highs in a row. Each one searches a ply less

		if (depth >= 2 && std::abs(averageScore) < MATE_VAL - MAX_PLY)
		{
			delta += (int)((long long)averageScore * averageScore / AspScoreDiv);
			windowAlpha = averageScore - delta;
			windowBeta = averageScore + delta;
		}

		while (true)
		{
			int searchDepth = std::max(1, depth - failedHigh);
			int alpha = windowAlpha;
			int beta = windowBeta;
			int moveCount = 0;
			foundLegal = false;
			currentBestMove = Move();
			currentBestScore = -INF;

			for (const Move& move : moves)
			{
				searchStack[4].move = move;
				searchStack[4].pieceIndex = PieceIndex(engine->GetBoard()[GetStart(move)].GetPiece());
				searchStack[4].captured = CapturedBy(engine, move);

				engine->MakeMove(move);

				if (engine->InCheck(botColor)) { engine->UndoMove(); continue; }

				foundLegal = true;
				++nodesSearched;
				++moveCount;
				searchStack[4].moveCount = moveCount;
				previousMoves[1] = move;
				int nodesBefore = nodesSearched;

				// PVS, assuming good move ordering
				int score;
				if (moveCount == 1)
				{
					score = -Search(searchDepth - 1, 1, -beta, -alpha, false);
				}
				else
				{
					score = -Search(searchDepth - 1, 1, -alpha - 1, -alpha, true);
					if (!quitEarly && score > alpha && score < beta) // Move was good, full research
						score = -Search(searchDepth - 1, 1, -beta, -alpha, false);
				}

				engine->UndoMove();
				rootMoveNodes[GetStart(move) * 64 + GetEnd(move)] += nodesSearched - nodesBefore;

				if (quitEarly)
					break;

				auto elapsed = duration_cast<milliseconds>(steady_clock::now() - startTime).count();
				if (timePerTurn >= 0 && elapsed >= timePerTurn)
				{
					quitEarly = true;
					break;
				}

				if (score > currentBestScore)
				{
					if (moveCount > 1 && score > alpha)
						++newBestMoves; // A later move is now the best
					currentBestScore = score;
					currentBestMove = move;
				}

				alpha = std::max(alpha, currentBestScore);
				if (alpha >= beta)
					break;
			}

			if (quitEarly || !foundLegal)
				break;

			if (currentBestScore <= windowAlpha)
			{
				// Fail low. Scored below window, so lower bottom
				windowBeta = (windowAlpha + windowBeta) / 2;
				windowAlpha = std::max(currentBestScore - delta, -INF);
				failedHigh = 0;
			}
			else if (currentBestScore >= windowBeta)
			{
				// Fail high. Score above window, so raise top and search that first
				windowBeta = std::min(currentBestScore + delta, INF);
				++failedHigh;
				std::vector<Move>::iterator it = std::find(moves.begin(), moves.end(), currentBestMove);
				if (it != moves.end())
					std::rotate(moves.begin(), it, it + 1);
			}
			else
				break; // Score inside window

			delta += delta / 3; // Widen window faster every time
			if (delta > 500) { windowAlpha = -INF; windowBeta = INF; }
		}

		if (foundLegal)
		{
			if (!quitEarly)
			{
				bestMove = currentBestMove;
				bestScore = currentBestScore;
				averageScore = averageScore == -INF ? bestScore : (2 * bestScore + averageScore) / 3;
			}
			else
			{
				// If better move found in partial search
				if (currentBestScore > bestScore)
				{
					bestScore = currentBestScore;
					bestMove = currentBestMove;
				}
				break; // If quit early break
			}
		}

		// Report the finished iteration (an unfinished one has already left the loop)
		if (foundLegal && !isHelper)
			PrintInfo(depth, bestScore, bestMove);

		// Extradite mate for bot
		// Cast to avoid integer overflow
		if ((long long)bestScore >= (MATE_VAL - MAX_PLY))
			break;

		auto elapsed = duration_cast<milliseconds>(steady_clock::now() - startTime).count();
		// Keep searching until limit
		if (depth == maxDepth)
			if (isHelper ? maxDepth < MAX_PLY - 2 : elapsed < timePerTurn)
				++maxDepth;

		// Stop searching if time limit is reached
		if (timePerTurn >= 0 && elapsed >= timePerTurn)
			break;

		// If the best move changed or the score dropped, spend more time on this position
		if (bestMove == previousBestMove)
			++sameBestMove;
		else
			sameBestMove = 0;
		previousBestMove = bestMove;
		bestMoveChanges = bestMoveChanges / 2 + newBestMoves;
		newBestMoves = 0;

		// Stockfish inspired time management
		double scale = 1.0 + 1.8 * bestMoveChanges;
		if (sameBestMove >= 8)
			scale *= 0.6;
		if (previousScore != -INF && std::abs(previousScore) < MATE_VAL - MAX_PLY)
			scale *= std::clamp(1.0 + (previousScore - bestScore) / 12.0, 1.0, 3.0);

		// The more of the nodes the best move got, the surer the search is about it
		if (depth >= 6 && nodesSearched > 0)
		{
			double share = (double)rootMoveNodes[GetStart(bestMove) * 64 + GetEnd(bestMove)] / nodesSearched;
			scale *= (NodeTMBase - NodeTMMult * share) / 100.0;
		}

		// The next depth would probably take 2-3x longer, so don't start it
		if (softTime >= 0 && elapsed >= softTime * scale)
			break;
	}

	if (isHelper)
	{
		nodesSearched = 0;
		return bestMove; // Only the main thread plays a move
	}

	int share = nodesSearched > 0 ? (int)(100LL * rootMoveNodes[GetStart(bestMove) * 64 + GetEnd(bestMove)] / nodesSearched) : 0;
	std::cout << "info string Making " << MoveToUCI(bestMove) << " with score " << bestScore << ", " << share << "% of the nodes" << std::endl;
	lastSearchScore = bestScore;
	nodesSearched = 0;

	Piece movingPiece = engine->GetBoard()[GetStart(bestMove)].GetPiece();
	if (!engine->ValidMove(movingPiece, bestMove)) throw "Invalid move";

	if (!MoveIsNull(bestMove))
		return bestMove;
	else
		throw "Move was null\n";
}

// The correction history entries of the current position
int Bot::CorrectionEntries(const SearchStackEntry* ss, int16_t* entries[])
{
	const BitboardBoard& board = engine->GetBitboardBoard();
	int us = IsWhite(GameState::currentPlayer) ? 0 : 1;
	int count = 0;
	entries[count++] = &pawnCorrection[us][PawnCorrectionIndex(board)];
	entries[count++] = &pieceCorrection[us][0][PieceCorrectionIndex(board, 0)];
	entries[count++] = &pieceCorrection[us][1][PieceCorrectionIndex(board, 1)];
	// The last two moves, like the continuation history
	if ((ss - 1)->pieceIndex >= 0 && (ss - 2)->pieceIndex >= 0)
		entries[count++] = &contCorrection[((ss - 2)->pieceIndex * 64 + GetEnd((ss - 2)->move)) * 768
		+ (ss - 1)->pieceIndex * 64 + GetEnd((ss - 1)->move)];
	return count;
}

// The static eval plus what the correction history learned about positions like this one
int Bot::CorrectedEval(int rawEval, const SearchStackEntry* ss)
{
	int16_t* entries[8];
	int count = CorrectionEntries(ss, entries);
	int correction = 0;
	for (int i = 0; i < count; ++i)
		correction += *entries[i];

	// A correction never makes an eval look like a tablebase win or a mate
	return std::clamp(rawEval + correction / CORRECTION_GRAIN, -(TB_WIN - MAX_PLY) + 1, TB_WIN - MAX_PLY - 1);
}

// Moves this position's entries a little toward the error the search found. Deeper searches are trusted more
void Bot::UpdateCorrection(const SearchStackEntry* ss, int depth, int error)
{
	int weight = std::min(depth + 1, CorrectionWeight); // Out of 256
	int target = std::clamp(error, -1000, 1000) * CORRECTION_GRAIN;
	int16_t* entries[8];
	int count = CorrectionEntries(ss, entries);
	for (int i = 0; i < count; ++i)
	{
		int value = (*entries[i] * (256 - weight) + target * weight) / 256;
		*entries[i] = (int16_t)std::clamp(value, -CORRECTION_LIMIT, CORRECTION_LIMIT);
	}
}

// Cuckoo tables (Marcl van Kervinck's idea from stockfish 10+)
// Every move a knight, bishop, rook, queen, or king can make on an empty board, stored
// by how it changes the zobrist key. When the current key and the key of an earlier position differ
// by one of these, one move might get back there
struct CuckooTables
{
	uint64_t keys[8192] = {};
	Move moves[8192] = {};
	CuckooTables();
};

// The two places a key can sit in the cuckoo tables
static inline int Cuckoo1(uint64_t key) { return (int)(key & 8191); }
static inline int Cuckoo2(uint64_t key) { return (int)((key >> 16) & 8191); }

CuckooTables::CuckooTables()
{
	Zobrist zobrist; // Makes the same numbers as the engines
	for (int index = 0; index < 12; ++index)
	{
		Pieces type = (Pieces)(index / 2 + 1);
		if (type == Pieces::PAWN)
			continue;
		for (int a = 0; a < 64; ++a)
		{
			for (int b = a + 1; b < 64; ++b)
			{
				int rows = std::abs(a / 8 - b / 8);
				int cols = std::abs(a % 8 - b % 8);
				bool straight = rows == 0 || cols == 0;
				bool diagonal = rows == cols;
				bool reaches = type == Pieces::KNIGHT ? rows * cols == 2
					: type == Pieces::BISHOP ? diagonal
					: type == Pieces::ROOK ? straight
					: type == Pieces::QUEEN ? straight || diagonal
					: std::max(rows, cols) == 1;
				if (!reaches)
					continue;

				// Put it in its first place. A key already there moves to its other place and so on
				uint64_t key = zobrist.piece[index][a] ^ zobrist.piece[index][b] ^ zobrist.sideToMove;
				Move move = EncodeMove(a, b);
				int slot = Cuckoo1(key);
				while (true)
				{
					std::swap(keys[slot], key);
					std::swap(moves[slot], move);
					if (move == 0)
						break;
					slot = slot == Cuckoo1(key) ? Cuckoo2(key) : Cuckoo1(key);
				}
			}
		}
	}
}

// The STM can play a move that brings back a position from earlier in this search. Then it can't
// do worse than a draw
bool Bot::UpcomingRepetition(int ply)
{
	static const CuckooTables cuckoo; // Made the first time this runs

	// Only positions since the last capture, pawn move or null move can come back
	SearchStackEntry* ss = &searchStack[ply + 4];
	int end = GameState::halfmoves;
	for (int back = 1; back <= ply && back <= end; ++back)
	{
		if ((ss - back)->nullMove)
		{
			end = back - 1;
			break;
		}
	}

	const std::vector<uint64_t>& keys = engine->GetPositionStack();
	int last = (int)keys.size() - 1;
	Bitboard occupied = engine->GetBitboardBoard().occupied;

	// An odd number of plies back the opponent was to move, so one of ours can get there
	for (int back = 3; back <= end && back < ply; back += 2)
	{
		uint64_t moveKey = keys[last] ^ keys[last - back];
		int slot = Cuckoo1(moveKey);
		if (cuckoo.keys[slot] != moveKey)
		{
			slot = Cuckoo2(moveKey);
			if (cuckoo.keys[slot] != moveKey)
				continue;
		}

		// The move is only possible if nothing stands in the way
		Move move = cuckoo.moves[slot];
		if ((BetweenBB(GetStart(move), GetEnd(move)) & occupied) == 0)
			return true;
	}
	return false;
}

// Every square the opponent attacks
Bitboard Bot::Threats()
{
	const BitboardBoard& board = engine->GetBitboardBoard();
	int them = IsWhite(GameState::currentPlayer) ? 1 : 0;
	const Bitboard* theirs = board.pieceBitboards[them];
	Bitboard attacked = Movegen::GetKingAttacks()[std::countr_zero(theirs[5])];
	for (Bitboard p = theirs[0]; p; p &= p - 1)
		attacked |= Movegen::GetPawnAttacks()[them][std::countr_zero(p)];
	for (Bitboard p = theirs[1]; p; p &= p - 1)
		attacked |= Movegen::GetKnightAttacks()[std::countr_zero(p)];
	for (Bitboard p = theirs[2] | theirs[4]; p; p &= p - 1)
		attacked |= Movegen::BishopAttacks(std::countr_zero(p), board.occupied);
	for (Bitboard p = theirs[3] | theirs[4]; p; p &= p - 1)
		attacked |= Movegen::RookAttacks(std::countr_zero(p), board.occupied);
	return attacked;
}

int Bot::Search(int depth, int ply, int alpha, int beta, bool cutNode)
{
	if (ply >= MAX_PLY - 1) // Per-ply buffers end at MAX_PLY
		return Eval(GameState::currentPlayer, engine);

	// Check time every 512 nodes (& faster than %)
	if ((nodesSearched & 511) == 0)
	{
		if (isHelper)
		{
			// Helpers don't use the clock
			helperNodes.fetch_add(512, std::memory_order_relaxed);
			if (helpersStop.load(std::memory_order_relaxed))
			{
				quitEarly = true;
				return alpha;
			}
		}
		if (nodeLimit > 0 && nodesSearched >= nodeLimit) { quitEarly = true; return alpha; }
		auto elapsed = duration_cast<milliseconds>(steady_clock::now() - startTime).count();
		if (timePerTurn >= 0 && elapsed >= timePerTurn) // Negative = no limit ("go infinite")
		{
			quitEarly = true;
			return alpha;
		}
	}
	Color movingColor = GameState::currentPlayer;

	// +4 for buffer so we never need to worry about indexing
	SearchStackEntry* ss = &searchStack[ply + 4];

	bool followingNullMove = (ss - 1)->nullMove; // Used for this search only
	ss->moveCount = 0;
	(ss + 2)->statScore = 0;
	(ss + 2)->cutoffCount = 0;
	bool pvNode = (beta - alpha) > 1;
	bool inCheck = engine->InCheck(movingColor);
	ss->inCheck = inCheck;

	if (engine->IsDraw() || engine->IsRepetitionDraw(ply)) return 0;

	if (alpha < 0 && UpcomingRepetition(ply))
	{
		alpha = 0;
		if (alpha >= beta)
			return alpha;
	}

	// Mate distance pruning. A shorter mate was found higher up, so no score here can beat it
	alpha = std::max(alpha, -(MATE_VAL - ply));
	beta = std::min(beta, MATE_VAL - ply - 1);
	if (alpha >= beta)
		return alpha;

	if (depth <= 0 || engine->IsOver()) return Qsearch(alpha, beta, ply);
	ss->threats = Threats();

	uint64_t key = engine->GetZobristKey();
	int ttScore = 0;
	uint32_t ttMove = 0; // ttProbe only writes these on a key match
	// No TT cutoffs in PV nodes: they would cut the principal variation short. The probe still
	// runs so the stored move can be searched first.
	bool excluded = ss->excludedMove != 0;
	ss->doubleExtensions = (ss - 1)->doubleExtensions;
	int ttEval = NO_EVAL;
	if (tt.ttProbe(key, depth, alpha, beta, ttScore, ttMove, &ttEval) && !pvNode && !excluded)
	{
		int score = ScoreFromTT(ttScore, ply);

		// Stockfish 11: the TT move gets the history update a real cutoff would've given it
		Piece p = engine->GetBoard()[GetStart(ttMove)].GetPiece();
		if (ttMove && p.GetType() != Pieces::NONE && p.GetColor() == movingColor)
		{
			bool quiet = !MoveIsCapture(ttMove, engine->GetBitboardBoard()) && GetPromotion(ttMove) == (int)Pieces::NONE;
			int& history = QuietHistory(PieceIndex(p), ttMove, ss->threats);
			if (score >= beta)
			{
				if (quiet)
				{
					if (killerMoves[ply][0] != ttMove)
					{
						killerMoves[ply][1] = killerMoves[ply][0];
						killerMoves[ply][0] = ttMove;
					}
					UpdateHistory(history, HistoryBonus(depth));
					UpdateContinuation(ss, PieceIndex(p), GetEnd(ttMove), HistoryBonus(depth));
				}
				// The opponent's quiet move was one of its first two tries and it got refuted
				if ((ss - 1)->moveCount <= 2 && (ss - 1)->pieceIndex >= 0 && (ss - 1)->captured == Pieces::NONE)
					UpdateContinuation(ss - 1, (ss - 1)->pieceIndex, GetEnd((ss - 1)->move), -HistoryBonus(depth + 1));
			}
			else if (quiet)
			{
				UpdateHistory(history, -HistoryBonus(depth));
				UpdateContinuation(ss, PieceIndex(p), GetEnd(ttMove), -HistoryBonus(depth));
			}
		}
		return score;
	}

	// Check if the tablebase knows the exact result of this position
	static const int tbPieces = tb.MaxPieces();
	if (!excluded && tbPieces > 0 && GameState::halfmoves == 0
		&& std::popcount(engine->GetBitboardBoard().occupied) <= tbPieces
		&& !GameState::whiteCastlingRights[0] && !GameState::whiteCastlingRights[1]
		&& !GameState::blackCastlingRights[0] && !GameState::blackCastlingRights[1])
	{
		int wdl = tb.ProbeWDLSearch(engine->GetBitboardBoard(), IsWhite(movingColor), GameState::enPassantTarget);
		if (wdl != -99)
		{
			// A win is "at least this good", a loss "at most"
			int score = wdl > 0 ? TB_WIN - ply : wdl < 0 ? -(TB_WIN - ply) : 0;
			uint8_t bound = wdl > 0 ? TT_BETA : wdl < 0 ? TT_ALPHA : TT_EXACT;
			if (bound == TT_EXACT || (bound == TT_BETA && score >= beta) || (bound == TT_ALPHA && score <= alpha))
			{
				tt.ttStore(key, std::min(depth + 6, MAX_PLY - 1), ScoreToTT(score, ply), 0, bound);
				return score;
			}
		}
	}

	// Stockfish 11: a new eval goes down a little when the opponents last move had a good history
	int rawEval = inCheck ? NO_EVAL : (ttEval != NO_EVAL ? ttEval
		: Eval(movingColor, engine) - (followingNullMove ? 0 : (ss - 1)->statScore / StatEvalDiv));
	int staticEval = inCheck ? NO_EVAL : CorrectedEval(rawEval, ss);
	ss->staticEval = staticEval;

	// The opponent's quiet move gets history from how much is changed the static eval
	if (!inCheck && !excluded && (ss - 1)->pieceIndex >= 0 && (ss - 1)->captured == Pieces::NONE && (ss - 1)->staticEval != NO_EVAL)
	{
		int bonus = std::clamp(-EvalHistoryMult * ((ss - 1)->staticEval + staticEval), -HistBonusMax, HistBonusMax);
		int prevPiece = (ss - 1)->pieceIndex;
		UpdateHistory(QuietHistory(prevPiece, (ss - 1)->move, (ss - 1)->threats), bonus);
	}

	int refinedEval = staticEval;
	if (!inCheck && !excluded)
	{
		TTEntry entry;
		if (tt.ttLookup(key, entry) && entry.flag != TT_UNKNOWN && std::abs(entry.score) < MATE_VAL - MAX_PLY)
		{
			int ttValue = ScoreFromTT(entry.score, ply);
			if (entry.flag == TT_EXACT || (entry.flag == TT_BETA && ttValue > refinedEval)
				|| (entry.flag == TT_ALPHA && ttValue < refinedEval))
				refinedEval = ttValue;
		}
	}

	// Stockfish 11: the position is on the PV now or was earlier
	bool ttPv = pvNode;
	if (!ttPv)
	{
		TTEntry pvEntry;
		ttPv = tt.ttLookup(key, pvEntry) && pvEntry.pv;
	}
	if (!excluded)
		ss->ttPv = ttPv;

	// If the eval has improved since our last term. Used for more aggressive pruning
	bool improving = false;
	if (!inCheck)
	{
		if ((ss - 2)->staticEval != NO_EVAL)
			improving = staticEval > (ss - 2)->staticEval;
		else if ((ss - 4)->staticEval != NO_EVAL)
			improving = staticEval > (ss - 4)->staticEval;
		else
			improving = true;
	}

	if (!pvNode && !inCheck && !excluded)
	{
		// Razoring
		if (depth <= 2 && !followingNullMove &&
			(refinedEval + (RazorMargin * depth) < alpha))
		{
			int qEval = Qsearch(alpha - 1, alpha, ply); // Same position, so same ply
			if (qEval < alpha) return qEval;
		}
	}

	// Reverse futility pruning
	if (!pvNode && !inCheck && !excluded && depth <= RFPDepth
		&& refinedEval - RFPMargin * std::max(0, depth - improving) >= beta
		&& refinedEval < MATE_VAL - MAX_PLY)
		return (refinedEval + beta) / 2; // Blend to be a bit safer

	// Null move reduction
	const BitboardBoard& board = engine->GetBitboardBoard();
	// Most zugzwang happens in pawn-king endgames, so avoid that
	int c = IsWhite(movingColor) ? 0 : 1;
	bool hasNonPawn = (board.pieceBitboards[c][(int)Pieces::KNIGHT - 1] |
		board.pieceBitboards[c][(int)Pieces::BISHOP - 1] |
		board.pieceBitboards[c][(int)Pieces::ROOK - 1] |
		board.pieceBitboards[c][(int)Pieces::QUEEN - 1]) != 0;

	if (!pvNode && !inCheck && !excluded && hasNonPawn && refinedEval >= beta && !(ss - 1)->nullMove
		&& (ss - 1)->statScore < NMPStatScore && ply >= nmpMinPly
		&& refinedEval >= staticEval && staticEval >= beta - NMPStaticMult * depth + NMPStaticBase - NMPStaticImp * improving) // Stockfish 11
	{
		// Adaptive reduction
		int reduction = NMPBase + depth / NMPDepthDiv + std::min((refinedEval - beta) / NMPEvalDiv, 2);

		ss->nullMove = true;
		ss->move = 0;
		ss->pieceIndex = -1;
		ss->captured = Pieces::NONE;

		engine->MakeNullMove();
		tt.Prefetch(engine->GetZobristKey());
		previousMoves[ply + 1] = Move();
		int nullScore = -Search(depth - reduction, ply + 1, -beta, -beta + 1, !cutNode);
		engine->UndoNullMove();

		ss->nullMove = false;
		if (quitEarly) return alpha;

		if (nullScore >= beta)
		{
			if (nullScore >= MATE_VAL - MAX_PLY)
				nullScore = beta;
			if (nmpMinPly || depth < NMPVerifyDepth)
				return nullScore; // Fail hair beta cutoff

			// At high depth a wrong cutoff costs a lot, so check it with a normal search that
			// doesn't allow null moves for the next few plies
			nmpMinPly = ply + 3 * (depth - reduction) / 4;
			int verified = Search(depth - reduction, ply, beta - 1, beta, false);
			nmpMinPly = 0;
			if (quitEarly) return alpha;
			if (verified >= beta)
				return nullScore;
		}
	}

	// ProbCut, if a capture beats beta by a big margin even in a shallow search,
	// the full search would probably fail high too
	const int probCutBeta = beta + ProbCutMargin - ProbCutImproving * improving;
	if (!pvNode && !inCheck && !excluded && depth >= 5 && std::abs(beta) < MATE_VAL - MAX_PLY)
	{
		TTEntry entry;
		bool ttSaysNo = tt.ttLookup(key, entry) && entry.depth >= depth - 3
			&& ScoreFromTT(entry.score, ply) < probCutBeta;

		if (!ttSaysNo)
		{
			std::vector<Move>& captures = probCutLists[ply];
			Movegen::GetAllMoves(captures, movingColor, engine->GetBitboardBoard(), engine, true, true);
			OrderMoves(captures, ply, true);

			for (const Move& move : captures)
			{
				// Only captures that win enough material to probably get there
				if (!SEE(move, probCutBeta - staticEval))
					continue;

				ss->move = move;
				ss->pieceIndex = PieceIndex(engine->GetBoard()[GetStart(move)].GetPiece());
				ss->captured = CapturedBy(engine, move);

				engine->MakeMove(move);
				tt.Prefetch(engine->GetZobristKey());

				if (engine->InCheck(movingColor))
				{
					engine->UndoMove();
					continue;
				}
				previousMoves[ply + 1] = move;
				++nodesSearched;

				// Cheap qsearch, and confirm with shallow search if it passes
				int score = -Qsearch(-probCutBeta, -probCutBeta + 1, ply + 1);
				if (!quitEarly && score >= probCutBeta)
					score = -Search(depth - 4, ply + 1, -probCutBeta, -probCutBeta + 1, !cutNode);
				engine->UndoMove();

				if (quitEarly) return alpha;
				if (score >= probCutBeta)
				{
					tt.ttStore(key, depth - 3, ScoreToTT(score, ply), move, TT_BETA, rawEval);
					return score;
				}
			}
		}
	}

	// ProbCut in check means no shallow search here, but a TT move that captured and beat beta is enough
	if (inCheck && !pvNode && !excluded && ttMove && MoveIsCapture(ttMove, engine->GetBitboardBoard()) && std::abs(beta) < MATE_VAL - MAX_PLY)
	{
		TTEntry pcEntry;
		if (tt.ttLookup(key, pcEntry) && (pcEntry.flag == TT_BETA || pcEntry.flag == TT_EXACT) && pcEntry.depth >= depth - 4
			&& pcEntry.score >= beta + InCheckProbCutMargin && std::abs(pcEntry.score) < MATE_VAL - MAX_PLY)
			return beta + InCheckProbCutMargin;
	}

	// Internal iterative reduction. If there's no TT move, this position hasn't been searched
	// so move ordering is poor and a search is expensive. So search it shallower.
	int iirReduction = (depth >= 4 && !ttMove && !excluded) ? 1 : 0;

	// Singular extension. If every move except TT fails below TT score
	// the TT move is the only good move so search it one ply deeper
	int singularExtension = 0;
	TTEntry ttEntry;
	if (!excluded && ttMove && depth >= 6 && ply < 2 * rootDepth
		&& tt.ttLookup(key, ttEntry)
		&& ttEntry.depth >= depth - 3
		&& ttEntry.flag != TT_ALPHA // Score is exact or lower bound
		&& std::abs(ttEntry.score) < MATE_VAL - MAX_PLY)
	{
		int singularBeta = ttEntry.score - SEMargin * depth / 8;
		int singularDepth = (depth - 1) / 2;

		ss->excludedMove = ttMove;
		int score = Search(singularDepth, ply, singularBeta - 1, singularBeta, cutNode);
		ss->excludedMove = 0;
		if (quitEarly) return alpha;

		if (score < singularBeta)
		{
			singularExtension = 1; // No move comes close, extend the TT move

			// Double extension, nothing comes near, so the TT move is forced
			if (!pvNode && score < singularBeta - DoubleExtMargin && (ss - 1)->doubleExtensions < 6)
				singularExtension = 2;
		}
		else if (singularBeta >= beta)
			return singularBeta; // Multicut
		else if (ScoreFromTT(ttEntry.score, ply) >= beta)
			singularExtension = pvNode ? -2 : -3; // Negative extension, search shallower. It fails high anyway
		else if (ScoreFromTT(ttEntry.score, ply) <= score || ScoreFromTT(ttEntry.score, ply) <= alpha)
			singularExtension = -1; // Another move is about as good, or the TT move won't clear alpha
	}

	// Moves come from the staged move generation
	MovePicker mp;
	mp.ply = ply;
	mp.ttMove = ttMove;
	mp.killer1 = killerMoves[ply][0];
	mp.killer2 = killerMoves[ply][1];
	if (ply > 0 && !MoveIsNull(previousMoves[ply]))
		mp.counter = counterMoves[(int)movingColor][GetStart(previousMoves[ply])][GetEnd(previousMoves[ply])];

	if (inCheck)
	{
		mp.inCheck = true;
		mp.kingSq = engine->GetKingPosition(movingColor);
		mp.evasionSquares = EvasionSquares(engine, movingColor);
	}

	int originalAlpha = alpha;
	uint32_t bestMove32 = 0;
	uint8_t flag = TT_ALPHA;

	int bestEval = -INF;

	int moveCount = 0;
	bool foundLegal = false;

	// For continuation history, record quiet moves that didn't cause a cutoff
	Move quietsTried[64];
	int quietCount = 0;

	// For capture history, record captures that didn't cause a cutoff
	Move capturesTried[32];
	int captureCount = 0;

	// For lmp
	int lmpLimit = (LMPBase + depth * depth) / (improving ? 1 : 2);

	// Stockfish 11: when the TT move is a capture, quiet moves are less likely to be good
	bool ttCapture = ttMove && (MoveIsCapture(ttMove, engine->GetBitboardBoard()) || GetPromotion(ttMove) != (int)Pieces::NONE);

	// Stockfish 11: when the opponent's move captured a minor/major piece and at most two rooks worth of mat
	// are left, every move here gets a ply more
	bool lastCaptureExtension = false;
	if ((int)(ss - 1)->captured > (int)Pieces::PAWN)
	{
		int pieceMaterial = 0; // Stockfish's middlegame values: knight 781, bishop 825, rook 1276, queen 2538
		for (int c = 0; c < 2; ++c)
			pieceMaterial += 781 * std::popcount(board.pieceBitboards[c][1]) + 825 * std::popcount(board.pieceBitboards[c][2])
			+ 1276 * std::popcount(board.pieceBitboards[c][3]) + 2538 * std::popcount(board.pieceBitboards[c][4]);
		lastCaptureExtension = pieceMaterial <= 2 * 1276;
	}

	// Loop through moves
	for (Move move = NextMove(mp); !MoveIsNull(move); move = NextMove(mp))
	{
		// Skip excluded move
		if (move == ss->excludedMove)
			continue;

		bool captureMove = MoveIsCapture(move, engine->GetBitboardBoard());
		bool isKillerMove = (move == killerMoves[ply][0] || move == killerMoves[ply][1]);
		bool isQuiet = !captureMove && GetPromotion(move) == (int)Pieces::NONE;
		bool givesCheck = engine->GivesCheck(move);

		// The depth a reduced search of this move would get
		int lmrDepth = depth - 1 - lmrTable[std::min(depth, 63)][std::min(moveCount + 1, 63)];

		// Late move pruning
		if (ply > 0 && !inCheck && isQuiet && hasNonPawn && bestEval > -(MATE_VAL - MAX_PLY) && !givesCheck)
		{
			if (depth <= LMPDepth && moveCount >= lmpLimit) { mp.skipQuiets = true; continue; }

			// Stockfish 11: this move's continuation histories after the opponent's last move and your last move
			int piece = PieceIndex(engine->GetBoard()[GetStart(move)].GetPiece());
			int to = GetEnd(move);
			int cont1 = (ss - 1)->pieceIndex >= 0 ? contHistory[((ss - 1)->pieceIndex * 64 + GetEnd((ss - 1)->move)) * 768 + piece * 64 + to] : 0;
			int cont2 = (ss - 2)->pieceIndex >= 0 ? contHistory[((ss - 2)->pieceIndex * 64 + GetEnd((ss - 2)->move)) * 768 + piece * 64 + to] : 0;
			int cont4 = (ss - 4)->pieceIndex >= 0 ? contHistory[((ss - 4)->pieceIndex * 64 + GetEnd((ss - 4)->move)) * 768 + piece * 64 + to] : 0;

			// Stockfish 11 countermove based pruning: both say the move is bad
			if (lmrDepth < CounterPruneDepth && cont1 + cont2 + cont4 < -ContPruneMargin * depth)
				continue;

			// Good history gives the move a deeper reduced search and vice versa
			lmrDepth += (QuietHistory(piece, move, ss->threats) + cont1 + cont2 + cont4) / LMRHistoryDiv;
			lmrDepth = std::max(lmrDepth, -2);

			int futilityValue = staticEval + FutilityBase + FutilityMult * lmrDepth;
			if (lmrDepth <= FutilityDepth && futilityValue <= alpha)

			{
				bestEval = std::max(bestEval, futilityValue);
				continue;
			}

			// SEE pruning quiet moves. Skip quiet moves that hang material
			lmrDepth = std::max(lmrDepth, 0);
			if (lmrDepth <= SEEQuietDepth && !SEE(move, -SEEQuietMult * lmrDepth * lmrDepth))
				continue;
		}

		// Futility pruning for captures. Even winning the piece can't get the static eval up to alpha
		if (ply > 0 && !inCheck && captureMove && hasNonPawn && !givesCheck && bestEval > -(MATE_VAL - MAX_PLY)
			&& lmrDepth <= FutilityDepth
			&& staticEval + CaptureFutilityBase + CaptureFutilityMult * lmrDepth + PieceValue(Piece(CapturedBy(engine, move)))
			+ CaptureHistoryEntry(move) / CaptureFutilityHistDiv < alpha)
			continue;

		if (ply > 0 && !inCheck && (!isQuiet || givesCheck) && hasNonPawn && depth <= SEECaptureDepth && bestEval > -(MATE_VAL - MAX_PLY)
			&& !SEE(move, -SEECaptureMult * depth))
			continue;

		// Stockfish 11 extentions: the last captures, castling, and the killer pushing a passed pawn to its 6th or 7th rank
		bool goodMovePushExtension = lastCaptureExtension || IsCastle(move);
		if (!goodMovePushExtension && move == killerMoves[ply][0] && engine->GetBoard()[GetStart(move)].GetPiece().GetType() == Pieces::PAWN)
		{
			int to = GetEnd(move);
			int row = to / 8;
			int col = to % 8;
			bool white = movingColor == Color::WHITE;
			if (white ? row <= 2 : row >= 5)
			{
				// Passed pawn
				Bitboard files = 0x0101010101010101ULL << col;
				if (col > 0) files |= 0x0101010101010101ULL << (col - 1);
				if (col < 7) files |= 0x0101010101010101ULL << (col + 1);
				Bitboard ahead = white ? ((1ULL << (row * 8)) - 1) : ~((1ULL << ((row + 1) * 8)) - 1);
				goodMovePushExtension = !(files & ahead & board.pieceBitboards[white ? 1 : 0][0]);
			}
		}

		ss->move = move;
		ss->pieceIndex = PieceIndex(engine->GetBoard()[GetStart(move)].GetPiece());
		ss->captured = CapturedBy(engine, move);

		if (inCheck && !CanEvade(move, mp.kingSq, mp.evasionSquares))
			continue; // Illegal

		engine->MakeMove(move);
		tt.Prefetch(engine->GetZobristKey());

		// Check for illegal moves
		if (engine->InCheck(movingColor))
		{
			engine->UndoMove();
			continue;
		}

		++nodesSearched;
		++moveCount;
		ss->moveCount = moveCount;
		bool opponentInCheck = engine->InCheck(Opponent(movingColor));
		foundLegal = true;

		int eval;

		int newDepth = depth - 1 - iirReduction;
		if (move == ttMove && singularExtension)
			newDepth += singularExtension;
		else if (goodMovePushExtension)
			newDepth += 1;
		else if (opponentInCheck && depth > CheckExtensionDepth) // A check high up in the tree is worth a closer look
			newDepth += 1;
		ss->doubleExtensions = (ss - 1)->doubleExtensions + (move == ttMove &&
			singularExtension == 2 ? 1 : 0);

		previousMoves[ply + 1] = move;

		// Reduce later moves more because we assume they are worse from move ordering
		int reduction = 0;
		bool lmr = false; // This move gets a reduced search because its a cut node
		if (!isQuiet && moveCount > 1 && depth >= 2 && (!ttPv || cutNode || moveCount >= lmpLimit
			|| (staticEval != NO_EVAL && staticEval + PieceValue(Piece(ss->captured)) <= alpha)))
		{
			// Stockfish 11: a late capture, or one that can't get the score up to alpha
			lmr = true;
			reduction = lmrTable[std::min(depth, 63)][std::min(moveCount, 63)];
			if (!pvNode)         reduction++;
			if (!improving)      reduction++;
			if (depth < CaptureLMRDepth && moveCount > 2) reduction++;
			reduction = std::clamp(reduction, 0, newDepth - 1);
		}
		else if (moveCount > 1 && depth >= 2 && isQuiet) // Stockfish 11: from the second move, in check too
		{
			lmr = true;
			// Get fine tuned adjustment
			reduction = lmrTable[std::min(depth, 63)][std::min(moveCount, 63)];

			// Tuned adjustments
			if (!ttPv)					  reduction++;
			else						  reduction--;
			if (!improving)				  reduction++;
			if (opponentInCheck)		  reduction--;
			if (isKillerMove)			  reduction--;
			if ((ss - 1)->moveCount > OppMoveCount) reduction--; // The opponent had to try many moves to get here
			if (ttCapture)				  reduction++;
			if (singularExtension > 0)	  reduction -= 2; // TT move is singular
			if (pvNode)					  reduction -= 2 + 12 / (3 + depth); // In the PV itself even less, more so near the leaves
			if ((ss + 1)->cutoffCount > 3) reduction++;

			// Stockfish 11: two more at a cut node. Otherwise two less for a move that takes a piece out of
			// a capture. Moving back would lose material
			if (cutNode)
				reduction += 2;
			else if (engine->GetBoard()[GetEnd(move)].GetPiece().GetType() != Pieces::PAWN
				&& !SEE(EncodeMove(GetEnd(move), GetStart(move)), 0))
				reduction -= 2;

			// Reduce moves that have often caused cutoffs less
			int piece = ss->pieceIndex;
			int to = GetEnd(move);
			int history = QuietHistory(piece, move, ss->threats);
			for (int back : { 1, 2, 4 })
			{
				SearchStackEntry* prev = ss - back;
				if (prev->pieceIndex >= 0)
					history += contHistory[(prev->pieceIndex * 64 + GetEnd(prev->move)) * 768 + piece * 64 + to];
			}

			// Stockfish 11: one less when this move's history is fine and the opponent's was bad
			// and vice versa
			ss->statScore = history;
			if (ss->statScore >= -102 && (ss - 1)->statScore < -114)
				reduction--;
			else if ((ss - 1)->statScore >= -116 && ss->statScore < -154)
				reduction++;

			reduction -= history / LMRHistoryDiv;

			// Stop from jumping into qsearch
			reduction = std::clamp(reduction, -1, newDepth - 1);
		}

		// Principal variation search (see GetMove). In a non-PV node the window is already
		// (alpha, alpha + 1), so the re-search condition can never be true there.
		if (moveCount == 1)
		{
			eval = -Search(newDepth, ply + 1, -beta, -alpha, pvNode ? false : !cutNode);
		}
		else
		{
			eval = -Search(newDepth - reduction, ply + 1, -alpha - 1, -alpha, lmr ? true : !cutNode);

			// Research, still null window
			if (!quitEarly && reduction > 0 && eval > alpha)
			{
				int reducedDepth = newDepth - reduction;
				bool deeper = eval > bestEval + LMRDeeperBase + LMRDeeperMult * reduction;
				bool evenDeeper = eval > alpha + LMREvenDeeper && ss->doubleExtensions <= 6;
				bool shallower = eval < bestEval + newDepth / 2;
				ss->doubleExtensions += evenDeeper;
				newDepth += deeper + evenDeeper - shallower;

				if (newDepth > reducedDepth)
					eval = -Search(newDepth, ply + 1, -alpha - 1, -alpha, !cutNode);

				// The continuation history learns whether the move held up at full depth
				int bonus = eval <= alpha ? -HistoryBonus(newDepth) : eval >= beta ? HistoryBonus(newDepth) : 0;
				UpdateContinuation(ss, ss->pieceIndex, GetEnd(move), bonus);
			}

			// Full PV research
			if (!quitEarly && eval > alpha && eval < beta)
				eval = -Search(newDepth, ply + 1, -beta, -alpha, false);
		}

		engine->UndoMove();

		if (quitEarly) return alpha;

		if (eval > bestEval)
		{
			bestEval = eval;
			bestMove32 = move;
		}

		// Once a move raised alpha in a PV node, the other moves only have to show they're not better
		// A shallower search does that
		if (eval > alpha && eval < beta && depth > 1 && std::abs(eval) < MATE_VAL - MAX_PLY)
			depth -= depth > 3 && depth < 12 ? 2 : 1;

		bool raisedAlpha = eval > alpha;
		alpha = std::max(alpha, eval);
		if (alpha >= beta)
		{
			ss->statScore = 0;
			ss->cutoffCount += 1 + !ttMove;
			break;
		}

		// Remember the moves that didn't raise alpha, to penalise them when another move turns out best
		if (!raisedAlpha)
		{
			if (isQuiet && quietCount < 64)
				quietsTried[quietCount++] = move;
			else if (captureMove && captureCount < 32)
				capturesTried[captureCount++] = move;
		}
	}

	// History updates for the best move, whenever it raised alpha. That's a beta cutoff, or the best move
	// of a PV node
	if (bestEval > originalAlpha)
	{
		Move move = bestMove32;
		bool captureMove = MoveIsCapture(move, engine->GetBitboardBoard());
		int bonus = HistoryBonus(depth + (bestEval > beta + BigCutoffMargin)); // More when it beat beta by a lot

		// Stockfish 11: the opponent's quiet first move got refuted
		if (((ss - 1)->moveCount == 1 || (ply > 0 && (ss - 1)->move == killerMoves[ply - 1][0]))
			&& (ss - 1)->pieceIndex >= 0 && (ss - 1)->captured == Pieces::NONE)
			UpdateContinuation(ss - 1, (ss - 1)->pieceIndex, GetEnd((ss - 1)->move), -HistoryBonus(depth + 1));

		// Capture history, reward the best capture, and penalize the other captures
		if (captureMove)
			UpdateHistory(CaptureHistoryEntry(move), bonus);
		for (int i = 0; i < captureCount; ++i)
			UpdateHistory(CaptureHistoryEntry(capturesTried[i]), -bonus);

		if (!captureMove && (Pieces)GetPromotion(move) == Pieces::NONE)
		{
			if (killerMoves[ply][0] != move)
			{
				killerMoves[ply][1] = killerMoves[ply][0];
				killerMoves[ply][0] = move;
			}

			int from = GetStart(move);
			int to = GetEnd(move);
			Piece movingPiece = engine->GetBoard()[from].GetPiece();
			int pieceType = (int)movingPiece.GetType() - 1;

			// Reward the best move
			UpdateHistory(QuietHistory(PieceIndex(movingPiece), move, ss->threats), bonus);

			// Penalise the quiet moves searched before it that didn't raise alpha
			for (int i = 0; i < quietCount; ++i)
			{
				Move q = quietsTried[i];
				Piece p = engine->GetBoard()[GetStart(q)].GetPiece();
				UpdateHistory(QuietHistory(PieceIndex(p), q, ss->threats), -bonus);
			}

			// Countermove heuristic
			Move prev = previousMoves[ply]; // The move that led to this node (moveLists[ply - 1][0] was just the parent's first move)
			if (ply > 0 && !MoveIsNull(prev))
			{
				int prevFrom = GetStart(prev);
				int prevTo = GetEnd(prev);
				counterMoves[(int)movingPiece.GetColor()][prevFrom][prevTo] = move;
			}

			// Continuation history: reward the best move, penalise the quiet moves tried before it
			UpdateContinuation(ss, PieceIndex(movingPiece), to, bonus);
			for (int i = 0; i < quietCount; ++i)
			{
				Move q = quietsTried[i];
				UpdateContinuation(ss, PieceIndex(engine->GetBoard()[GetStart(q)].GetPiece()), GetEnd(q), -bonus);
			}
		}
	}

	// Check checkmate/stalemate
	if (!foundLegal)
	{
		// Excluded was only legal move
		if (excluded) return alpha;
		engine->CheckKingInCheck();
		if (engine->InCheck(movingColor))
		{
			bestEval = -(MATE_VAL - ply);
		}
		else bestEval = 0; // Stalemate
	}

	// Stockfish 11: every move failed low, so the opponent's quiet move that led here was good
	// The bonus grows with the depth, node type, how clearly it failed low, and how many moves they tried
	if (foundLegal && !excluded && bestEval <= originalAlpha
		&& (ss - 1)->pieceIndex >= 0 && (ss - 1)->captured == Pieces::NONE)
	{
		int mult = (depth > 5) + (pvNode || cutNode) + (bestEval < originalAlpha - FailLowMargin * depth) + ((ss - 1)->moveCount > OppMoveCount);
		UpdateContinuation(ss - 1, (ss - 1)->pieceIndex, GetEnd((ss - 1)->move), HistoryBonus(depth) * mult);
	}

	// No move got past alpha, so the opponent's move was probably good. If the position before it was on the PV, this joins it
	if (bestEval <= originalAlpha && !excluded)
		ttPv = ttPv || ((ss - 1)->ttPv && depth > 3);

	// Update TT
	int bestScore = bestEval;
	if (bestScore <= originalAlpha) flag = TT_ALPHA;
	else if (bestScore >= beta) flag = TT_BETA;
	else flag = TT_EXACT;

	// The correction history learns how far the search ended up from the static eval.
	// Not when a capture or promotion is the best move and only when the bound shows which was the eval was off
	bool noisyBest = bestScore > originalAlpha && (MoveIsCapture(bestMove32, engine->GetBitboardBoard())
		|| GetPromotion(bestMove32) != (int)Pieces::NONE);
	if (!inCheck && !excluded && foundLegal && !noisyBest && std::abs(bestScore) < TB_WIN - MAX_PLY
		&& !(flag == TT_BETA && bestScore <= staticEval) && !(flag == TT_ALPHA && bestScore >= staticEval))
		UpdateCorrection(ss, depth, bestScore - staticEval);

	if (!excluded)
		tt.ttStore(key, depth - iirReduction, ScoreToTT(bestScore, ply), bestMove32, flag | (ttPv ? TT_PV : 0), rawEval);

	return bestScore;
}

int Bot::Qsearch(int alpha, int beta, int ply, int qply)
{
	if (ply >= MAX_PLY - 1)
		return Eval(GameState::currentPlayer, engine);

	if ((nodesSearched & 511) == 0) // Check time every 512 nodes
	{
		if (isHelper)
		{
			helperNodes.fetch_add(512, std::memory_order_relaxed);
			if (helpersStop.load(std::memory_order_relaxed))
			{
				quitEarly = true;
				return alpha;
			}
		}
		if (nodeLimit > 0 && nodesSearched >= nodeLimit) { quitEarly = true; return alpha; }
		auto elapsed = duration_cast<milliseconds>(steady_clock::now() - startTime).count();
		if (timePerTurn >= 0 && elapsed >= timePerTurn)
		{
			quitEarly = true;
			return alpha;
		}
	}

	Color movingColor = GameState::currentPlayer;
	if (engine->IsDraw())
		return 0;

	bool pvNode = (beta - alpha) > 1;
	uint64_t key = engine->GetZobristKey();
	int ttScore = 0;
	uint32_t ttMove = 0;
	int ttEval = NO_EVAL;

	// Only the first qsearch ply tries quiet checks so those TT entries count as depth 0 and deeper ones as -1
	bool inCheck = engine->InCheck(movingColor);
	const int ttDepth = (inCheck || qply == 0) ? 0 : -1;
	if (tt.ttProbe(key, ttDepth, alpha, beta, ttScore, ttMove, &ttEval) && !pvNode)
		return ScoreFromTT(ttScore, ply);

	int standPat = -INF;
	auto storeTT = [&](int score, uint8_t flag, Move move)
		{
			TTEntry existing;
			if (tt.ttLookup(key, existing) && existing.depth > ttDepth)
				return;
			tt.ttStore(key, ttDepth, ScoreToTT(score, ply), move, flag, standPat == -INF ? NO_EVAL : standPat);
		};

	const int originalAlpha = alpha;
	Move bestMove = Move();

	int bestScore = -INF;

	int standPatScore = -INF; // The static eval or the TT score when that's a better guess
	if (!inCheck)
	{
		standPat = ttEval != NO_EVAL ? ttEval : Eval(movingColor, engine);
		standPatScore = CorrectedEval(standPat, &searchStack[ply + 4]);

		// A TT score above the static eval that is a lower bound is closer to the truth
		TTEntry entry;
		if (tt.ttLookup(key, entry) && std::abs(entry.score) < MATE_VAL - MAX_PLY
			&& (entry.flag == TT_EXACT || (entry.flag == TT_BETA && entry.score > standPatScore) || (entry.flag == TT_ALPHA && entry.score < standPatScore)))
			standPatScore = entry.score;


		if (standPatScore >= beta)
		{
			storeTT(standPatScore, TT_BETA, 0);
			return standPatScore;
		}
		bestScore = standPatScore;
		if (standPatScore > alpha)
			alpha = standPatScore;
	}

	std::vector<Move>& moves = qMoveLists[ply];
	Movegen::GetAllMoves(moves, movingColor, engine->GetBitboardBoard(), engine,
		!inCheck, !inCheck && qply >= 1);

	if (inCheck)
	{
		KeepEvasions(moves, engine->GetKingPosition(movingColor), EvasionSquares(engine, movingColor));
		searchStack[ply + 4].threats = Threats();
	}

	int* scores = qMoveScores[ply];
	ScoreMoves(moves, scores, ply, !inCheck, ttMove);

	bool foundLegal = false;
	int moveCount = 0;
	int quietEvasions = 0;
	SearchStackEntry* ss = &searchStack[ply + 4];
	const int recaptureSquare = (ss - 1)->pieceIndex >= 0 ? GetEnd((ss - 1)->move) : -1; // Where the opponents last move went

	for (size_t moveIndex = 0; moveIndex < moves.size(); ++moveIndex)
	{
		PickMove(moves, scores, moveIndex);
		const Move move = moves[moveIndex];
		bool givesCheck = engine->GivesCheck(move);
		bool recapture = GetEnd(move) == recaptureSquare;
		bool captureMove = MoveIsCapture(move, engine->GetBitboardBoard());

		// Losing exchange
		if (!inCheck && qply >= 5 && !recapture)
			continue;
		++moveCount;

		if (quietEvasions >= 2 && bestScore > -(MATE_VAL - MAX_PLY))
			break;

		// Losing exchange. A bishop for a knight is fine
		if (!inCheck && !SEE(move, -QSSEEMargin))
			continue;

		// Delta pruning. If a free capture can't get score up to alpha
		if (!inCheck && GetPromotion(move) == (int)Pieces::NONE && !givesCheck && !recapture)
		{
			// Only the first two captures. After that just checks, recaptures, and promotions
			if (moveCount > 2)
				continue;

			Piece captured = engine->GetBoard()[GetEnd(move)].GetPiece();
			int gain = IsEnPassant(move) ? 100 : PieceValue(captured);
			int futilityValue = standPatScore + gain + QSDeltaMargin;
			if (gain > 0 && futilityValue <= alpha)
			{
				bestScore = std::max(bestScore, futilityValue);
				continue;
			}

			// Not even the margin gets to alpha so only a capture that wins material can
			if (standPatScore + QSDeltaMargin <= alpha && !SEE(move, 1))
			{
				bestScore = std::max(bestScore, standPatScore + QSDeltaMargin);
				continue;
			}
		}

		// A quiet check or evasion that both continuation histories call bad
		int piece = PieceIndex(engine->GetBoard()[GetStart(move)].GetPiece());
		if (!captureMove && bestScore > -(MATE_VAL - MAX_PLY) && (ss - 1)->pieceIndex >= 0 && (ss - 2)->pieceIndex >= 0
			&& contHistory[((ss - 1)->pieceIndex * 64 + GetEnd((ss - 1)->move)) * 768 + piece * 64 + GetEnd(move)] < 0
			&& contHistory[((ss - 2)->pieceIndex * 64 + GetEnd((ss - 2)->move)) * 768 + piece * 64 + GetEnd(move)] < 0)
			continue;

		ss->move = move;
		ss->pieceIndex = piece;
		ss->captured = CapturedBy(engine, move);
		previousMoves[ply + 1] = move;

		engine->MakeMove(move);
		tt.Prefetch(engine->GetZobristKey());

		if (engine->InCheck(movingColor))
		{
			engine->UndoMove();
			continue;
		}
		foundLegal = true;
		++nodesSearched;
		quietEvasions += inCheck && !captureMove;

		int score = -Qsearch(-beta, -alpha, ply + 1, qply + 1);
		engine->UndoMove();

		if (quitEarly)
			return alpha;

		if (score >= beta)
		{
			storeTT(score, TT_BETA, move);
			return score; // Cutoff
		}

		if (score > bestScore)
		{
			bestScore = score;
			bestMove = move;
		}

		if (score > alpha)
			alpha = score;
	}

	if (inCheck && !foundLegal)
		return -(MATE_VAL - ply);

	storeTT(bestScore, bestScore > originalAlpha ? TT_EXACT : TT_ALPHA, bestMove);
	return bestScore;
}