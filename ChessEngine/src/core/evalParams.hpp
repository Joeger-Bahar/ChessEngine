#pragma once
// All the evaluation weights
// S(middlegame, endgame), in centipawns.

// Pawn, knight, bishop, rook, queen
constexpr S PieceValue[5] = {
	S(82, 94), S(337, 281), S(365, 297), S(477, 512), S(1025, 936),
};

// Early and endgame. Raw values so they can be pasted/tweaked easily.
constexpr int RawPSTMid[6][64] =
{
	// Pawn
	{
		  0,   0,   0,   0,   0,   0,  0,   0,
		 98, 134,  61,  95,  68, 126, 34, -11,
		 -6,   7,  26,  31,  65,  56, 25, -20,
		-14,  13,   6,  21,  23,  12, 17, -23,
		-27,  -2,  -5,  12,  17,   6, 10, -25,
		-26,  -4,  -4, -10,   3,   3, 33, -12,
		-35,  -1, -20, -23, -15,  24, 38, -22,
		  0,   0,   0,   0,   0,   0,  0,   0,
	},
	// Knight
	{
		-167, -89, -34, -49,  61, -97, -15, -107,
		 -73, -41,  72,  36,  23,  62,   7,  -17,
		 -47,  60,  37,  65,  84, 129,  73,   44,
		  -9,  17,  19,  53,  37,  69,  18,   22,
		 -13,   4,  16,  13,  28,  19,  21,   -8,
		 -23,  -9,  12,  10,  19,  17,  25,  -16,
		 -29, -53, -12,  -3,  -1,  18, -14,  -19,
		-105, -21, -58, -33, -17, -28, -19,  -23,
	},
	// Bishop
	{
		-29,   4, -82, -37, -25, -42,   7,  -8,
		-26,  16, -18, -13,  30,  59,  18, -47,
		-16,  37,  43,  40,  35,  50,  37,  -2,
		 -4,   5,  19,  50,  37,  37,   7,  -2,
		 -6,  13,  13,  26,  34,  12,  10,   4,
		  0,  15,  15,  15,  14,  27,  18,  10,
		  4,  15,  16,   0,   7,  21,  33,   1,
		-33,  -3, -14, -21, -13, -12, -39, -21,
	},
	// Rook
	{
		  32,  42,  32,  51, 63,  9,  31,  43,
		 27,  32,  58,  62, 80, 67,  26,  44,
		 -5,  19,  26,  36, 17, 45,  61,  16,
		-24, -11,   7,  26, 24, 35,  -8, -20,
		-36, -26, -12,  -1,  9, -7,   6, -23,
		-45, -25, -16, -17,  3,  0,  -5, -33,
		-44, -16, -20,  -9, -1, 11,  -6, -71,
		-19, -13,   1,  17, 16,  7, -37, -26,
	},
	// Queen
	{
		-28,   0,  29,  12,  59,  44,  43,  45,
		-24, -39,  -5,   1, -16,  57,  28,  54,
		-13, -17,   7,   8,  29,  56,  47,  57,
		-27, -27, -16, -16,  -1,  17,  -2,   1,
		 -9, -26,  -9, -10,  -2,  -4,   3,  -3,
		-14,   2, -11,  -2,  -5,   2,  14,   5,
		-35,  -8,  11,   2,   8,  15,  -3,   1,
		 -1, -18,  -9,  10, -15, -25, -31, -50,
	},
	// King
	{
		-65,  23,  16, -15, -56, -34,   2,  13,
		 29,  -1, -20,  -7,  -8,  -4, -38, -29,
		 -9,  24,   2, -16, -20,   6,  22, -22,
		-17, -20, -12, -27, -30, -25, -14, -36,
		-49,  -1, -27, -39, -46, -44, -33, -51,
		-14, -14, -22, -46, -44, -30, -15, -27,
		  1,   7,  -8, -64, -43, -16,   9,   8,
		-15,  36,  12, -54,   8, -28,  24,  14,
	},
};
constexpr int RawPSTEnd[6][64] =
{
	// Pawn
	{
		  0,   0,   0,   0,   0,   0,   0,   0,
		178, 173, 158, 134, 147, 132, 165, 187,
		 94, 100,  85,  67,  56,  53,  82,  84,
		 32,  24,  13,   5,  -2,   4,  17,  17,
		 13,   9,  -3,  -7,  -7,  -8,   3,  -1,
		  4,   7,  -6,   1,   0,  -5,  -1,  -8,
		 13,   8,   8,  10,  13,   0,   2,  -7,
		  0,   0,   0,   0,   0,   0,   0,   0,
	},
	// Knight
	{
		-58, -38, -13, -28, -31, -27, -63, -99,
		-25,  -8, -25,  -2,  -9, -25, -24, -52,
		-24, -20,  10,   9,  -1,  -9, -19, -41,
		-17,   3,  22,  22,  22,  11,   8, -18,
		-18,  -6,  16,  25,  16,  17,   4, -18,
		-23,  -3,  -1,  15,  10,  -3, -20, -22,
		-42, -20, -10,  -5,  -2, -20, -23, -44,
		-29, -51, -23, -15, -22, -18, -50, -64,
	},
	// Bishop
	{
		-14, -21, -11,  -8, -7,  -9, -17, -24,
		 -8,  -4,   7, -12, -3, -13,  -4, -14,
		  2,  -8,   0,  -1, -2,   6,   0,   4,
		 -3,   9,  12,   9, 14,  10,   3,   2,
		 -6,   3,  13,  19,  7,  10,  -3,  -9,
		-12,  -3,   8,  10, 13,   3,  -7, -15,
		-14, -18,  -7,  -1,  4,  -9, -15, -27,
		-23,  -9, -23,  -5, -9, -16,  -5, -17,
	},
	// Rook
	{
		  13, 10, 18, 15, 12,  12,   8,   5,
		11, 13, 13, 11, -3,   3,   8,   3,
		 7,  7,  7,  5,  4,  -3,  -5,  -3,
		 4,  3, 13,  1,  2,   1,  -1,   2,
		 3,  5,  8,  4, -5,  -6,  -8, -11,
		-4,  0, -5, -1, -7, -12,  -8, -16,
		-6, -6,  0,  2, -9,  -9, -11,  -3,
		-9,  2,  3, -1, -5, -13,   4, -20,
	},
	// Queen
	{
		-9,  22,  22,  27,  27,  19,  10,  20,
		-17,  20,  32,  41,  58,  25,  30,   0,
		-20,   6,   9,  49,  47,  35,  19,   9,
		  3,  22,  24,  45,  57,  40,  57,  36,
		-18,  28,  19,  47,  31,  34,  39,  23,
		-16, -27,  15,   6,   9,  17,  10,   5,
		-22, -23, -30, -16, -16, -23, -36, -32,
		-33, -28, -22, -43,  -5, -32, -20, -41,
	},
	// King
	{
		-74, -35, -18, -18, -11,  15,   4, -17,
		-12,  17,  14,  17,  17,  38,  23,  11,
		 10,  17,  23,  15,  20,  45,  44,  13,
		 -8,  22,  24,  27,  26,  33,  26,   3,
		-18,  -4,  21,  24,  27,  23,   9, -11,
		-19,  -3,  11,  21,  23,  16,   7,  -9,
		-27, -11,   4,  13,  14,   4,  -5, -17,
		-53, -34, -21, -11, -28, -14, -24, -43
	},
};

// Pawn, knight, bishop, rook, queen, king. a8 first, White's side
// Fill in PST using the hardcoded values
constexpr std::array<std::array<S, 64>, 6> MakePST()
{
	std::array<std::array<S, 64>, 6> pst{};
	for (int piece = 0; piece < 6; ++piece)
		for (int sq = 0; sq < 64; ++sq)
			pst[piece][sq] = S(RawPSTMid[piece][sq], RawPSTEnd[piece][sq]);
	return pst;
}
constexpr auto PST = MakePST();

// By number of useful squares: 4 per square, 0 at 4 squares
constexpr S MobilityKnight[9] = {
	S(-16, -16), S(-12, -12), S(-8, -8), S(-4, -4), S(0, 0), S(4, 4), S(8, 8), S(12, 12),
	S(16, 16),
};

// 5 per square, 0 at 6 squares
constexpr S MobilityBishop[14] = {
	S(-30, -30), S(-25, -25), S(-20, -20), S(-15, -15), S(-10, -10), S(-5, -5), S(0, 0), S(5, 5),
	S(10, 10), S(15, 15), S(20, 20), S(25, 25), S(30, 30), S(35, 35),
};

// 2 per square (4 in the endgame), 0 at 7 squares
constexpr S MobilityRook[15] = {
	S(-14, -28), S(-12, -24), S(-10, -20), S(-8, -16), S(-6, -12), S(-4, -8), S(-2, -4), S(0, 0),
	S(2, 4), S(4, 8), S(6, 12), S(8, 16), S(10, 20), S(12, 24), S(14, 28),
};

// 1 per square (2 in the endgame), 0 at 13 squares
constexpr S MobilityQueen[28] = {
	S(-13, -26), S(-12, -24), S(-11, -22), S(-10, -20), S(-9, -18), S(-8, -16), S(-7, -14), S(-6, -12),
	S(-5, -10), S(-4, -8), S(-3, -6), S(-2, -4), S(-1, -2), S(0, 0), S(1, 2), S(2, 4),
	S(3, 6), S(4, 8), S(5, 10), S(6, 12), S(7, 14), S(8, 16), S(9, 18), S(10, 20),
	S(11, 22), S(12, 24), S(13, 26), S(14, 28),
};

// Two bishops, more in the endgame
constexpr S BishopPair = S(30, 50);

// Per knight per own pawn: knights like closed positions
constexpr S KnightPawns = S(2, 2);

// Per rook per own pawn: rooks like open positions
constexpr S RookPawns = S(-2, -2);

// No pawn of ours on a neighbouring file
constexpr S Isolated = S(-10, -15);

// Another of our pawns in front of it
constexpr S Doubled = S(-10, -20);

// Can't be supported and can't safely advance
constexpr S Backward = S(-8, -10);

// Isolated or backward on a half-open file
constexpr S WeakUnopposed = S(-5, -10);

// By rank (index = rank - 1 from our side): stuck far up the board, it can't support the attack
constexpr S BlockedPawn[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(0, 0), S(-5, -5), S(-5, -5), S(0, 0), S(0, 0),
};

// A pawn of ours beside it, by rank
constexpr S Phalanx[8] = {
	S(0, 0), S(2, 1), S(4, 3), S(8, 6), S(15, 12), S(25, 20), S(40, 30), S(0, 0),
};

// Defended by a pawn of ours, by rank
constexpr S Supported[8] = {
	S(0, 0), S(0, 0), S(5, 3), S(7, 5), S(10, 8), S(15, 12), S(25, 20), S(0, 0),
};

// Passed pawn, by rank
constexpr S PassedRank[8] = {
	S(0, 0), S(5, 10), S(5, 15), S(10, 25), S(20, 45), S(40, 80), S(70, 130), S(0, 0),
};

// Passed pawn by rank, per square our king is from the square in front of it
constexpr S PassedOurKing[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(0, -2), S(0, -4), S(0, -6), S(0, -8), S(0, 0),
};

// Per square their king is from it
constexpr S PassedTheirKing[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(0, 4), S(0, 8), S(0, 12), S(0, 16), S(0, 0),
};

// Nothing of theirs attacks or blocks the way to promotion
constexpr S PassedFreePath[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(5, 10), S(10, 20), S(20, 40), S(30, 60), S(0, 0),
};

// Only the next square is safe
constexpr S PassedSafeStop[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(2, 5), S(5, 10), S(10, 20), S(15, 30), S(0, 0),
};

// Something stands right in front of it
constexpr S PassedBlocked[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(-3, -5), S(-5, -10), S(-8, -15), S(-10, -20), S(0, 0),
};

// Defended by a pawn, no enemy pawn can chase it
constexpr S KnightOutpost = S(25, 15);

constexpr S BishopOutpost = S(15, 10);

// A knight that can jump to an outpost
constexpr S ReachableOutpost = S(10, 5);

// A pawn right in front shields it
constexpr S MinorBehindPawn = S(8, 2);

// Per own pawn on the bishop's colour
constexpr S BishopPawns = S(-2, -4);

// Sees both center squares of a long diagonal
constexpr S BishopLongDiagonal = S(15, 0);

// Per square away from our king
constexpr S KnightKingDistance = S(-3, -2);

constexpr S BishopKingDistance = S(-2, -1);

// No pawns on the file
constexpr S RookOpenFile = S(25, 10);

// No pawn of ours on the file
constexpr S RookSemiOpenFile = S(12, 6);

constexpr S RookOnQueenFile = S(5, 5);

// Our knight or bishop attacks a pawn, knight, bishop, rook, queen, king
constexpr S ThreatByMinor[6] = {
	S(5, 15), S(25, 30), S(25, 30), S(40, 40), S(50, 50), S(0, 0),
};

// Our rook attacks a weak pawn, knight, bishop, rook, queen, king
constexpr S ThreatByRook[6] = {
	S(3, 15), S(20, 25), S(20, 25), S(0, 15), S(40, 40), S(0, 0),
};

// Shut in by its own king (twice when the king can't castle)
constexpr S TrappedRook = S(-25, -5);

// Our king attacks a weak piece
constexpr S ThreatByKing = S(10, 30);

// Weak and undefended (or a piece we attack twice)
constexpr S Hanging = S(30, 20);

// A weak piece only their queen defends
constexpr S WeakQueenProtection = S(10, 0);

// Per square both sides fight over
constexpr S RestrictedPiece = S(3, 3);

// Our safe pawn attacks a piece
constexpr S ThreatBySafePawn = S(60, 35);

// A safe pawn push would attack a piece
constexpr S ThreatByPawnPush = S(15, 10);

// Per safe square a knight could attack their queen from
constexpr S KnightOnQueen = S(8, 5);

constexpr S SliderOnQueen = S(20, 10);

// [distance of the file from the edge][rank of our pawn, 0 = none]: unmoved pawns shelter best
constexpr S Shelter[4][8] = {
	{
		S(-25, 0), S(20, 0), S(12, 0), S(0, 0), S(-5, 0), S(-10, 0), S(-10, 0), S(0, 0),
	},
	{
		S(-25, 0), S(20, 0), S(12, 0), S(0, 0), S(-5, 0), S(-10, 0), S(-10, 0), S(0, 0),
	},
	{
		S(-25, 0), S(20, 0), S(12, 0), S(0, 0), S(-5, 0), S(-10, 0), S(-10, 0), S(0, 0),
	},
	{
		S(-25, 0), S(20, 0), S(12, 0), S(0, 0), S(-5, 0), S(-10, 0), S(-10, 0), S(0, 0),
	},
};

// [distance from the edge][rank of their most advanced pawn, 0 = none]: close is dangerous
constexpr S Storm[4][8] = {
	{
		S(0, 0), S(-10, 0), S(-30, 0), S(-20, 0), S(-10, 0), S(-5, 0), S(0, 0), S(0, 0),
	},
	{
		S(0, 0), S(-10, 0), S(-30, 0), S(-20, 0), S(-10, 0), S(-5, 0), S(0, 0), S(0, 0),
	},
	{
		S(0, 0), S(-10, 0), S(-30, 0), S(-20, 0), S(-10, 0), S(-5, 0), S(0, 0), S(0, 0),
	},
	{
		S(0, 0), S(-10, 0), S(-30, 0), S(-20, 0), S(-10, 0), S(-5, 0), S(0, 0), S(0, 0),
	},
};

// Their pawn stopped by ours, by its rank: less dangerous
constexpr S BlockedStorm[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(-8, 0), S(-4, 0), S(0, 0), S(0, 0), S(0, 0),
};

// [no pawn of ours on the king's file][no pawn of theirs on it]
constexpr S KingOnFile[2][2] = {
	{
		S(0, 0), S(-5, 0),
	},
	{
		S(-15, 0), S(-25, 0),
	},
};

// King on a flank without any pawns
constexpr S PawnlessFlank = S(-15, -40);

// Per enemy attack on our side near the king
constexpr S FlankAttacks = S(-2, 0);

// Per square from our closest pawn (endgame)
constexpr S KingPawnDistance = S(0, -8);

// Per unit of space (middlegame)
constexpr S Space = S(3, 0);

// King danger weights: knight, bishop, rook, queen attackers, attacks next to the king, weak ring squares,
// safe knight, bishop, rook, queen checks, unsafe checks, no queen, flank attacks, constant
constexpr S Danger[14] = {
	S(40, 40), S(30, 30), S(40, 40), S(60, 60), S(10, 10), S(15, 15), S(60, 60), S(40, 40), S(60, 60), S(50, 50), S(10, 10), S(-200, -200), S(2, 2), S(-40, -40),
};

// Complexity weights: passed pawns, pawns, outflanking, pawns on both flanks, infiltration, pawn endgame,
// almost unwinnable, constant
constexpr int Complexity[8] = { 5, 5, 4, 10, 10, 25, -20, -50 };

// For the side to move
constexpr S Tempo = S(20, 10);
