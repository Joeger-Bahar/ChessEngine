#pragma once
// ------- TUNED -------
// All the evaluation weights
// S(middlegame, endgame), in centipawns.

// Pawn, knight, bishop, rook, queen
constexpr S PieceValue[5] = {
	S(46, 149), S(291, 405), S(247, 472), S(326, 838), S(891, 1271),
};

// Early and endgame. Raw values so they can be pasted/tweaked easily.
constexpr int RawPSTMid[6][64] =
{
	// Pawn
	{
		  0,   0,   0,   0,   0,   0,   0,   0,
		 -6,   7,  -6,  51,  18,  -7, -18,   8,
		  8,  -3,   3,  57,  34,  17,  13,  -2,
		  3,   3,  -5,   5,   8,   9,   7,  -6,
		-16, -14,  -6,  -3,   3,   0, -10, -19,
		-21, -18, -14, -13,  -8,  -1,   9, -18,
		-21, -12,  -3, -12,  -7,   0,   9, -11,
		  0,   0,   0,   0,   0,   0,   0,   0,
	},
	// Knight
	{
		-97, -33,  -6,   6,  -2, -27,   1, -90,
		 20,  11,  21,  24,  24,  39,  -5, -20,
		 17,  17,  28,  32,  55,   2,  11,   1,
		 15,  11,  12,  23,  16,  17,  13,  14,
		 10,  25,  22,  10,   5,  20,   6,   1,
		 -7, -11,  -5,  -5,   8,  -8,   1, -17,
		-27,   5, -13, -10, -10,  -2, -25, -22,
		-17, -16, -21, -17,  -5, -17, -28,  -4,
	},
	// Bishop
	{
		-27,   4, -15, -12, -20, -16,   1, -22,
		 -3,  -8,  10, -22,  17, -32, -10,   6,
		  2,  15, -17,  18,   2,  40,   2,  21,
		-17,   6,   6,  17,  18,  15,  13,  -7,
		  6,   4,  -3,   4,  13,  12,  10,   4,
		 12,   8,  -7,  -3,   1,  -5,   2,  -6,
		 14,   1,  -4, -11, -12,   3,  -1,   1,
		  1,  14, -13, -15,  -1, -30, -11, -17,
	},
	// Rook
	{
		 15, -26,  10,  16,  -7,  10,   4,   0,
		 -1,  -8,  10,  24,   3,  12,  10,  14,
		-20,  -7,   3,  26,  27,  24,  21, -18,
		 10,  -7,  -4,  16,   7,  -3,  23,  -2,
		-13,   2, -11,   2, -10,   2,  -7,  -7,
		-15,  -3,  -3,  -2,  11,   3,  -8, -11,
		-31,  -8,  -3,   7,  11,  10,  -6, -32,
		-18, -11, -11,   2,   6,  -8, -20,  -4,
	},
	// Queen
	{
		-11,  -4,   6,  10,  -2,  10, -16,  -1,
		 -1,  -8,  11,   1, -15,   9,  10,   3,
		  1,  -4,   8,  14,  11,   8,  -2,   7,
		-10,   2,   2,   4,   4,  14,  -5,   5,
		  0,  -5,   3,  -8,  -3,   0,  10,   5,
		-10,   1,  -7,  -1,  -2,   5,   8,   1,
		 -1,   2,   4,   3,   6,   3,   3,   9,
		 -7, -12,  -6,  -3,  -7, -13, -28, -11,
	},
	// King
	{
		 -3,   2,   1,   0,   2,   0,  14,   2,
		  2,  14,   3,   7,   0,   7,   2,   4,
		  7,   2,  12,  21,  -2,  14,   5,  -1,
		 -9,  11,   1,   5,  -1,  -3,   0,  -8,
		-20,  -4,  -5,  -4,  -7,   4, -18,  -2,
		  4,   2, -12, -33, -19, -24,   1,  -6,
		-16,   2, -16, -27,  -9, -19,  12,  16,
		-12,   9,  19,  -8,  28,   0,  29,  23,
	},
};
constexpr int RawPSTEnd[6][64] =
{
	// Pawn
	{
		  0,   0,   0,   0,   0,   0,   0,   0,
		  9,  39,  19,  31,  14, -16, -28,  41,
		 15,  43,  35, -17,  -2,  10,  30,  19,
		  5,  -6,   7, -12, -11, -11,   2,  13,
		 -4,  -3, -23, -18, -28, -19, -13,  -7,
		-12, -14, -19,  -5, -17, -27, -17, -10,
		 -3,   0,   4,   6,  17,  -7,  -8,  -7,
		  0,   0,   0,   0,   0,   0,   0,   0,
	},
	// Knight
	{
		-17,   6,  20,   2,  13, -11,  -6, -24,
		 -9,  -2,  20,   4,  14,  15, -29,  20,
		-15,  -1,   4,  10,   8,  20,  -9,   7,
		 16,   8,   6,  11,  12,   9, -10,   4,
		 -2,  -9,   5,  10,  13,   5,   1,  12,
		-10,  -4,  -3,  -4,  -8, -11, -19,   6,
		  2,   7,  -4,  -9, -14, -17,  -2, -10,
		  0, -20,  -1,  -2,   8,   5, -16,  -8,
	},
	// Bishop
	{
		  0,   1, -12,  23, -13,   4,  24,  -5,
		  2, -18,   7,  -4,  16,  18,  -7,   9,
		 -5,  16,  10,   5,  10,   6,  -7, -30,
		 21,   7,   0,  16,   6,  -6,  -5,  -9,
		 -9,   3,  12,  21,  12,   5, -23,  -9,
		 -2,  12,   4,   4,  10, -20,   6, -13,
		  8, -24,   1,   3,  -3, -15, -29, -29,
		  9,   2, -15,  -8,  17,   4,  -6,  -7,
	},
	// Rook
	{
		 -3,  31,  13,  18,  15,  20,   7,   7,
		 -3,  15,   8,   2,   2,  -1,   5,  10,
		 16,   8,  -1,  -1,  -9, -10,  -8,  16,
		  4,   7,  12,  11,   1,  15,  16,   6,
		  1,   4,  15,   0,   4,  11,  11,  -6,
		  4,   6,  -5, -10, -30,  -4,  -2, -18,
		 -7,  -9,  -6, -16,  -9, -21,  -8,   6,
		 -8, -14,  -5, -16, -28, -17, -10, -43,
	},
	// Queen
	{
		 -6,   7,   5,   4,  -7,  14, -17,   9,
		 -8,   1,  12,  -1,  12,  18,   4,  17,
		 -4,  15,  13,  -2,   2,  10,  18,  -4,
		 -6,  15,  25,  12,  17,  -3,  23,   4,
		  7,  11,   8,   8,  15,  10,  11,  16,
		 -7,  -5,   2,  12,  -2,  11, -10, -11,
		 -3, -21, -19, -18, -12, -29, -18,  -6,
		-25,   0, -22, -22,  -8, -33, -15, -23,
	},
	// King
	{
		 -5,   8,   4,  -4,  -1,   7,  29,   2,
		 -2,  33,   9,   7,  11,  40,  21,   8,
		 10,  22,  35,  28,  22,  35,  52,  -8,
		 12,   4,  19,   9,  17,  24,  29,  -1,
		 -3,  19,   2,  -2,   9,   9,  17,   0,
		-17,  -1,  -9,  -2,  -9,  -4,  -9, -17,
		-16,  -8, -21,  -9, -24, -17, -17, -35,
		-11, -26, -31, -33, -63, -43, -40, -67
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

// By number of useful squares
constexpr S MobilityKnight[9] = {
	S(-16, -13), S(-30, -34), S(-13, -25), S(-6, -1), S(2, 5), S(5, 18), S(10, 15), S(12, 17),
	S(12, 17),
};

// Gains an amount per square
constexpr S MobilityBishop[14] = {
	S(-52, -4), S(-32, -19), S(-15, -18), S(-7, -8), S(-2, -4), S(2, 6), S(4, 5), S(6, 7),
	S(6, 13), S(8, 10), S(13, 7), S(18, -2), S(1, 11), S(3, -3),
};

constexpr S MobilityRook[15] = {
	S(-52, -32), S(-22, -37), S(-6, -23), S(-6, -18), S(-7, -3), S(-4, -2), S(-2, 2), S(1, 5),
	S(2, 9), S(6, 13), S(8, 16), S(10, 16), S(13, 25), S(22, 18), S(32, 11),
};

// How many squares available
constexpr S MobilityQueen[28] = {
	S(0, 0), S(-8, 5), S(-13, 1), S(-11, -4), S(-4, -7), S(-5, -20), S(-7, -12), S(-2, -25),
	S(0, -25), S(1, -6), S(3, 4), S(6, 2), S(4, 12), S(8, 5), S(7, 6), S(1, 30),
	S(1, 9), S(5, 10), S(4, 25), S(4, 18), S(13, -1), S(8, 5), S(15, -3), S(-3, 1),
	S(-8, -4), S(-12, -12), S(-3, -8), S(-5, -7),
};

// Material imbalance: what pieces are worth together, in 1/16 centipawn (16 = 1 centipawn).
// Row = one of our piece types, column = the type it pairs with: the bishop pair (1 if we have two bishops),
// pawns, knights, bishops, rooks, queens. A pair counts (number of row pieces) x (number of column pieces).
// ImbalanceOurs pairs our pieces with our own (the diagonal pairs a type with itself), ImbalanceTheirs with
// theirs. Only the entries left of the diagonal, and in Ours the diagonal itself, are used; the rest stay 0.
constexpr S ImbalanceOurs[6][6] = {
	//  pair           pawn           knight         bishop         rook           queen
	{ S(356, 434),   S(0, 0),       S(0, 0),       S(0, 0),       S(0, 0),       S(0, 0)       }, // Bishop pair
	{ S(-66, 60),    S(70, -17),    S(0, 0),       S(0, 0),       S(0, 0),       S(0, 0)       }, // Pawn
	{ S(-56, -207),  S(131, 270),   S(-12, -22),   S(0, 0),       S(0, 0),       S(0, 0)       }, // Knight
	{ S(-1, 94),     S(141, 157),   S(39, 42),     S(-118, 40),   S(0, 0),       S(0, 0)       }, // Bishop
	{ S(207, -101),  S(99, 144),    S(220, -160),  S(259, -80),   S(273, -397),  S(0, 0)       }, // Rook
	{ S(-76, 81),    S(165, 323),   S(-61, -114),  S(-107, -88),  S(-652, -109), S(-86, -31)   }, // Queen
};

constexpr S ImbalanceTheirs[6][6] = {
	//  pair          pawn          knight        bishop        rook          queen
	{ S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0)      }, // Bishop pair
	{ S(43, -86),   S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0)      }, // Pawn
	{ S(-11, -152), S(115, 193),  S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0)      }, // Knight
	{ S(-274, 391), S(154, 137),  S(176, -171), S(0, 0),      S(0, 0),      S(0, 0)      }, // Bishop
	{ S(-82, -314), S(140, 180),  S(-17, 94),   S(-68, -113), S(0, 0),      S(0, 0)      }, // Rook
	{ S(-86, -116), S(288, 671),  S(282, 465),  S(-73, 356),  S(-194, 372), S(0, 0)      }, // Queen
};

// Two bishops, more in the endgame
constexpr S BishopPair = S(30, 63);

// Per knight per own pawn: knights like closed positions
constexpr S KnightPawns = S(3, 10);

// Per rook per own pawn: rooks like open positions
constexpr S RookPawns = S(5, -8);

// No pawn of ours on a neighbouring file
constexpr S Isolated = S(-1, -11);

// Another of our pawns in front of it
constexpr S Doubled = S(-10, -22);

// Can't be supported and can't safely advance
constexpr S Backward = S(6, -15);

// Isolated or backward on a half-open file
constexpr S WeakUnopposed = S(-9, -5);

// By rank (index = rank - 1 from our side): stuck far up the board, it can't support the attack
constexpr S BlockedPawn[8] = {
	S(0, 0), S(-2, 15), S(2, 8), S(0, 0), S(-2, -8), S(2, -15), S(0, 0), S(0, 0),
};

// A pawn of ours beside it, by rank
constexpr S Phalanx[8] = {
	S(0, 0), S(5, -6), S(5, 4), S(8, 5), S(16, 26), S(56, 75), S(13, 32), S(0, 0),
};

// Defended by a pawn of ours, by rank
constexpr S Supported[8] = {
	S(0, 0), S(0, 0), S(13, 7), S(8, 9), S(16, 21), S(36, 40), S(45, 71), S(0, 0),
};

// Passed pawn, by rank
constexpr S PassedRank[8] = {
	S(0, 0), S(-8, 16), S(-11, 19), S(-32, 47), S(20, 62), S(36, 47), S(47, 109), S(0, 0),
};

// Passed pawn by rank, per square our king is from the square in front of it
constexpr S PassedOurKing[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(7, -16), S(1, -22), S(-3, -15), S(7, -23), S(0, 0),
};

// Per square their king is from it
constexpr S PassedTheirKing[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(1, 13), S(-3, 22), S(-1, 37), S(1, 62), S(0, 0),
};

// Nothing of theirs attacks or blocks the way to promotion
constexpr S PassedFreePath[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(0, 11), S(-2, 33), S(-14, 64), S(19, 65), S(0, 0),
};

// Only the next square is safe
constexpr S PassedSafeStop[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(-9, 11), S(7, 9), S(14, 17), S(0, 0), S(0, 0),
};

// Something stands right in front of it
constexpr S PassedBlocked[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(-9, -4), S(-12, -1), S(-1, -14), S(-36, -36), S(0, 0),
};

// Defended by a pawn, no enemy pawn can chase it
constexpr S KnightOutpost = S(13, 7);

constexpr S BishopOutpost = S(12, 11);

// A knight that can jump to an outpost
constexpr S ReachableOutpost = S(14, 2);

// A pawn right in front shields it
constexpr S MinorBehindPawn = S(4, 14);

// Per own pawn on the bishop's colour
constexpr S BishopPawns = S(-3, -3);

// Sees both center squares of a long diagonal
constexpr S BishopLongDiagonal = S(14, 15);

// Per square away from our king
constexpr S KnightKingDistance = S(-5, -4);

constexpr S BishopKingDistance = S(-5, -2);

// No pawns on the file
constexpr S RookOpenFile = S(18, 3);

// No pawn of ours on the file
constexpr S RookSemiOpenFile = S(11, 5);

constexpr S RookOnQueenFile = S(3, 10);

// Our knight or bishop attacks a pawn, knight, bishop, rook, queen, king
constexpr S ThreatByMinor[6] = {
	S(-1, 15), S(15, 31), S(32, 17), S(42, 6), S(38, 16), S(10, 5),
};

// Our rook attacks a weak pawn, knight, bishop, rook, queen, king
constexpr S ThreatByRook[6] = {
	S(1, 20), S(17, 20), S(20, 24), S(-8, 16), S(16, 1), S(21, 9),
};

// Shut in by its own king (twice when the king can't castle)
constexpr S TrappedRook = S(-17, -6);

// Our king attacks a weak piece
constexpr S ThreatByKing = S(16, 22);

// Weak and undefended (or a piece we attack twice)
constexpr S Hanging = S(15, 22);

// A weak piece only their queen defends
constexpr S WeakQueenProtection = S(4, 10);

// Per square both sides fight over
constexpr S RestrictedPiece = S(4, 0);

// Our safe pawn attacks a piece
constexpr S ThreatBySafePawn = S(53, 15);

// A safe pawn push would attack a piece
constexpr S ThreatByPawnPush = S(15, 13);

// Per safe square a knight could attack their queen from
constexpr S KnightOnQueen = S(7, -5);

constexpr S SliderOnQueen = S(10, -1);

// Per enemy piece the STM can win right away: undefended or attacked by cheaper piece
constexpr S ThreatSideToMove = S(36, 53);

// [distance of the file from the edge][rank of our pawn, 0 = none]: unmoved pawns shelter best
constexpr S Shelter[4][8] = {
	{
		S(-20, 4), S(16, -29), S(18, -24), S(7, -13), S(8, -4), S(-1, 18), S(33, 31), S(0, 0),
	},
	{
		S(-7, 3), S(28, -5), S(17, -15), S(-5, -4), S(-8, 8), S(19, 30), S(1, 27), S(0, 0),
	},
	{
		S(-15, -6), S(17, -1), S(-9, 9), S(3, -10), S(2, -4), S(14, -11), S(-11, 22), S(0, 0),
	},
	{
		S(-19, 0), S(1, -15), S(-3, -4), S(-15, 5), S(-14, 0), S(-34, 5), S(-23, -18), S(0, 0),
	},
};

// [distance from the edge][rank of their most advanced pawn, 0 = none]: close is dangerous
constexpr S Storm[4][8] = {
	{
		S(-8, -4), S(7, -23), S(16, -11), S(-11, 8), S(-5, 3), S(1, 5), S(3, -2), S(0, 0),
	},
	{
		S(3, 0), S(10, 22), S(21, 9), S(-6, 14), S(-12, 5), S(9, 5), S(1, 4), S(0, 0),
	},
	{
		S(10, 2), S(6, -24), S(11, 7), S(-1, 6), S(2, 5), S(0, 3), S(6, 3), S(0, 0),
	},
	{
		S(0, 11), S(-40, -13), S(-40, -11), S(-15, 15), S(0, -2), S(14, 4), S(6, -3), S(0, 0),
	},
};

// Their pawn stopped by ours, by its rank: less dangerous
constexpr S BlockedStorm[8] = {
	S(0, 0), S(0, 0), S(-9, -15), S(0, -4), S(10, 2), S(11, -10), S(3, -13), S(0, 0),
};

// [no pawn of ours on the king's file][no pawn of theirs on it]
constexpr S KingOnFile[2][2] = {
	{
		S(15, -1), S(5, 0),
	},
	{
		S(1, 2), S(-20, -1),
	},
};

// King on a flank without any pawns
constexpr S PawnlessFlank = S(47, -61);

// Per enemy attack on our side near the king
constexpr S FlankAttacks = S(0, 0);

// Per square from our closest pawn (endgame)
constexpr S KingPawnDistance = S(-3, -3);

// Per unit of space (middlegame)
constexpr S Space = S(4, -5);

// King danger weights: knight, bishop, rook, queen attackers, attacks next to the king, weak ring squares,
// safe knight, bishop, rook, queen checks, unsafe checks, no queen, flank attacks, constant
constexpr S Danger[14] = {
	S(33, 159), S(22, 140), S(8, 63), S(16, 131), S(15, -70), S(24, 34), S(107, 69), S(79, 574), S(81, 492), S(58, 345), S(26, 156), S(-166, -278), S(8, 35), S(-78, -248),
};

// Complexity weights: passed pawns, pawns, outflanking, pawns on both flanks, infiltration, pawn endgame,
// almost unwinnable, constant
constexpr int Complexity[8] = { 4, 4, 1, 41, 7, 41, -23, -85 };

// For the side to move
constexpr S Tempo = S(22, 13);
