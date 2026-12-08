#pragma once
// ------- TUNED -------
// All the evaluation weights
// S(middlegame, endgame), in centipawns.

// Pawn, knight, bishop, rook, queen
constexpr S PieceValue[5] = {
	S(37, 145), S(283, 402), S(231, 469), S(321, 821), S(841, 1252),
};

// Early and endgame. Raw values so they can be pasted/tweaked easily.
constexpr int RawPSTMid[6][64] =
{
	// Pawn
	{
		  0,   0,   0,   0,   0,   0,   0,   0,
		 -7,   3,  -6,  46,  18,  -7, -16,   9,
		  1,  -9,  -5,  44,  21,   5,   3, -12,
		  9,  10,  -2,   9,  11,  11,  11,  -1,
		-10, -11,  -2,   0,   7,   3,  -6, -15,
		-16, -18, -14, -13,  -8,  -3,   6, -18,
		-16,  -7,  -1, -10,  -5,   5,  12, -11,
		  0,   0,   0,   0,   0,   0,   0,   0,
	},
	// Knight
	{
		-94, -30,  -5,   6,  -3, -25,   1, -87,
		 19,  13,  22,  23,  23,  37,  -2, -15,
		 15,  17,  27,  32,  50,   1,   9,   0,
		 15,  10,  11,  24,  15,  17,  12,  13,
		 11,  23,  20,   8,   3,  19,   7,   1,
		 -6, -10,  -5,  -5,   7,  -8,   2, -17,
		-27,   6, -13, -10, -10,  -3, -24, -23,
		-17, -15, -19, -15,  -5, -16, -28,  -4,
	},
	// Bishop
	{
		-27,   5, -17, -14, -19, -17,   2, -21,
		 -2,  -9,   8, -19,  18, -34, -10,   4,
		  3,  15, -18,  13,  -3,  37,  -2,  22,
		-18,   6,   4,  15,  19,  15,   8,  -8,
		  8,   4,  -2,   6,  14,  10,   9,   1,
		 12,  10,  -6,   0,   1,  -4,   4,  -5,
		 16,   1,   0, -10,  -9,   2,   0,   2,
		  2,  17, -11, -15,  -1, -27,  -8, -16,
	},
	// Rook
	{
		 15, -22,  12,  19,  -4,   8,   4,   1,
		 -1,  -6,  12,  26,   5,  14,   7,  14,
		-18,  -7,   5,  26,  25,  21,  20, -21,
		  9,  -5,  -4,  16,   6,  -4,  20,  -8,
		-14,   3, -10,   0, -11,   2, -11, -10,
		-13,  -2,  -2,  -1,  12,   3, -11, -12,
		-30,  -8,  -2,   7,  11,  12,  -5, -33,
		-18, -11, -10,   2,   6,  -8, -21,  -5,
	},
	// Queen
	{
		 -7,  -2,   8,  12,   1,   8, -14,   3,
		  1,  -8,  11,  -1, -12,   5,   8,   5,
		  4,  -3,   8,  15,   6,  10,  -2,  10,
		 -7,   0,   2,   4,   1,  15,  -8,   8,
		  7,  -6,   0,  -8,  -4,  -1,   9,   6,
		 -6,   0,  -7,  -2,  -4,   6,   6,  -1,
		 -1,   2,   2,   1,   5,   2,   3,   5,
		 -7, -14,  -7,  -6, -10, -15, -28, -14,
	},
	// King
	{
		 -3,   1,   0,   0,   2,   0,  13,   2,
		  3,  16,   3,   5,   1,   6,   2,   3,
		  8,   3,  11,  21,   1,  13,   5,   0,
		-10,  13,   2,   5,  -2,  -6,   1,  -7,
		-18,  -5,  -5,  -6,  -9,   5, -23,   1,
		  5,   1, -12, -30, -21, -26,  -7,  -2,
		-14,   1, -17, -26,  -8, -19,   8,  19,
		-10,   4,  20,  -6,  30,   1,  27,  27,
	},
};
constexpr int RawPSTEnd[6][64] =
{
	// Pawn
	{
		  0,   0,   0,   0,   0,   0,   0,   0,
		 11,  41,  20,  31,   8, -17, -28,  35,
		  4,  31,  27, -26, -15,   2,  18,  13,
		  5,  -6,   7, -15, -10,  -4,   4,  14,
		  0,   1, -20, -17, -26, -16, -10,  -3,
		 -9,  -7, -13,  -1, -11, -19,  -9,  -5,
		 -1,   3,   5,   6,  19,  -7,  -5,  -4,
		  0,   0,   0,   0,   0,   0,   0,   0,
	},
	// Knight
	{
		-18,   6,  21,  -2,  14,  -8,  -2, -24,
		 -8,  -1,  21,   5,  12,  13, -25,  20,
		-13,  -3,   6,   8,   7,  18, -11,   5,
		 16,   4,   3,   9,  12,   4,  -7,   4,
		 -4,  -8,   4,  11,  13,   1,  -1,  11,
		 -9,  -5,  -2,  -4,  -7, -11, -19,   4,
		 -1,   9,  -3,  -7, -13, -13,   2,  -5,
		  2, -17,  -1,  -2,   6,   6, -17, -12,
	},
	// Bishop
	{
		  2,  -2, -10,  23, -14,   5,  22,  -4,
		  1, -16,   9,  -2,  12,  22,  -7,  10,
		 -5,  12,   9,   7,  14,   4,  -5, -30,
		 20,   7,  -1,  17,   2,  -8,  -3,  -9,
		-11,   1,  11,  15,  11,   5, -22,  -9,
		 -3,  13,   1,   5,  12, -16,   5, -10,
		  8, -24,   2,   2,  -3, -11, -31, -31,
		  8,   1, -17,  -4,  17,   4,  -3,  -8,
	},
	// Rook
	{
		 -5,  28,   9,  16,  16,  24,   8,   4,
		 -4,  12,   4,  -1,   3,   4,   6,   5,
		 12,   5,  -6,  -2,  -8,  -5,  -6,  17,
		  2,   3,  11,  10,   1,  17,  17,  10,
		  4,   1,  11,   2,   7,  13,  16,  -3,
		  1,   4,  -8, -13, -31,  -1,   0, -17,
		 -6,  -7,  -7, -18, -10, -21,  -4,   6,
		 -6, -13,  -7, -16, -25, -14,  -7, -40,
	},
	// Queen
	{
		 -3,   9,  11,   5,  -4,  14, -18,   7,
		 -9,   0,  10,   2,  15,  17,   5,  16,
		 -5,  13,  14,   0,   4,   9,  13,  -3,
		 -9,  14,  23,  10,  17,  -8,  18,  -2,
		  0,  12,  11,   6,  14,  12,   4,  11,
		-12,  -2,   3,  14,   0,  11, -11,  -7,
		 -4, -20, -13, -13, -10, -24, -20,  -5,
		-24,   0, -21, -21,  -7, -31, -14, -23,
	},
	// King
	{
		 -7,   5,   2,  -4,   0,   5,  25,  -1,
		 -3,  28,   2,   6,  10,  41,  16,   7,
		 13,  19,  34,  30,  22,  38,  50,  -3,
		 18,   6,  21,  12,  19,  26,  28,   0,
		 -6,  20,   4,   3,  10,   8,  18,  -2,
		-16,  -2,  -8,  -4,  -8,  -2,  -5, -16,
		-11,  -8, -21, -10, -24, -17, -16, -37,
		 -8, -26, -33, -34, -65, -44, -39, -68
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
	S(-15, -9), S(-30, -34), S(-13, -25), S(-6, -2), S(2, 4), S(6, 17), S(11, 14), S(13, 16),
	S(12, 15),
};

// Gains an amount per square
constexpr S MobilityBishop[14] = {
	S(-49, -5), S(-31, -19), S(-14, -19), S(-7, -9), S(-1, -5), S(3, 5), S(5, 3), S(7, 6),
	S(6, 11), S(9, 9), S(12, 9), S(17, -1), S(1, 12), S(2, 1),
};

constexpr S MobilityRook[15] = {
	S(-52, -29), S(-22, -37), S(-6, -22), S(-6, -16), S(-7, -1), S(-3, -2), S(-2, 3), S(1, 5),
	S(3, 8), S(7, 13), S(8, 15), S(11, 14), S(15, 20), S(22, 15), S(29, 13),
};

// How many squares available
constexpr S MobilityQueen[28] = {
	S(1, 0), S(-6, 7), S(-12, 4), S(-10, -2), S(-4, -4), S(-4, -19), S(-6, -12), S(-1, -25),
	S(0, -22), S(1, -7), S(3, 1), S(6, 0), S(4, 10), S(8, 3), S(6, 5), S(2, 27),
	S(0, 9), S(4, 9), S(4, 25), S(5, 14), S(10, 5), S(7, 6), S(14, -4), S(-4, 2),
	S(-9, -4), S(-13, -12), S(-3, -9), S(-6, -8),
};

// Material imbalance: what pieces are worth together, in 1/16 centipawn (16 = 1 centipawn).
// Row = one of our piece types, column = the type it pairs with: the bishop pair (1 if we have two bishops),
// pawns, knights, bishops, rooks, queens. A pair counts (number of row pieces) x (number of column pieces).
// ImbalanceOurs pairs our pieces with our own (the diagonal pairs a type with itself), ImbalanceTheirs with
// theirs. Only the entries left of the diagonal, and in Ours the diagonal itself, are used; the rest stay 0.
constexpr S ImbalanceOurs[6][6] = {
	//  pair          pawn          knight        bishop        rook          queen
	{ S(350, 397),  S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0)      }, // Bishop pair
	{ S(-67, 60),   S(61, -10),   S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0)      }, // Pawn
	{ S(-79, -180), S(145, 272),  S(-14, -21),  S(0, 0),      S(0, 0),      S(0, 0)      }, // Knight
	{ S(9, 107),    S(163, 154),  S(41, 36),    S(-118, 47),  S(0, 0),      S(0, 0)      }, // Bishop
	{ S(199, -120), S(119, 184),  S(242, -164), S(263, -71),  S(309, -433), S(0, 0)      }, // Rook
	{ S(-75, 60),   S(219, 410),  S(-45, -79),  S(-89, -51),  S(-649, 37),  S(-113, -33) }, // Queen
};

constexpr S ImbalanceTheirs[6][6] = {
	//  pair          pawn          knight        bishop        rook          queen
	{ S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0)      }, // Bishop pair
	{ S(45, -70),   S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0)      }, // Pawn
	{ S(-21, -141), S(121, 203),  S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0)      }, // Knight
	{ S(-293, 364), S(159, 155),  S(183, -152), S(0, 0),      S(0, 0),      S(0, 0)      }, // Bishop
	{ S(-83, -355), S(127, 199),  S(-33, 109),  S(-89, -93),  S(0, 0),      S(0, 0)      }, // Rook
	{ S(-93, -85),  S(329, 693),  S(303, 421),  S(-99, 347),  S(-162, 408), S(0, 0)      }, // Queen
};

// Two bishops, more in the endgame
constexpr S BishopPair = S(30, 63);

// Per knight per own pawn: knights like closed positions
constexpr S KnightPawns = S(3, 10);

// Per rook per own pawn: rooks like open positions
constexpr S RookPawns = S(5, -8);

// No pawn of ours on a neighbouring file
constexpr S Isolated = S(-1, -9);

// Another of our pawns in front of it
constexpr S Doubled = S(-10, -15);

// Can't be supported and can't safely advance
constexpr S Backward = S(6, -15);

// Isolated or backward on a half-open file
constexpr S WeakUnopposed = S(-7, -6);

// By rank (index = rank - 1 from our side): stuck far up the board, it can't support the attack
constexpr S BlockedPawn[8] = {
	S(0, 0), S(-9, 9), S(1, 6), S(0, 0), S(-1, -6), S(9, -9), S(0, 0), S(0, 0),
};

// A pawn of ours beside it, by rank
constexpr S Phalanx[8] = {
	S(0, 0), S(10, -11), S(12, -2), S(10, 1), S(24, 12), S(50, 58), S(6, 12), S(0, 0),
};

// Defended by a pawn of ours, by rank
constexpr S Supported[8] = {
	S(0, 0), S(0, 0), S(21, 1), S(13, 9), S(30, 24), S(48, 47), S(46, 84), S(0, 0),
};

// Passed pawn, by rank
constexpr S PassedRank[8] = {
	S(0, 0), S(-10, 19), S(-8, 17), S(-39, 38), S(7, 62), S(41, 52), S(41, 101), S(0, 0),
};

// Passed pawn by rank, per square our king is from the square in front of it
constexpr S PassedOurKing[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(10, -16), S(2, -22), S(-2, -15), S(5, -24), S(0, 0),
};

// Per square their king is from it
constexpr S PassedTheirKing[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(-1, 12), S(-4, 21), S(-4, 36), S(2, 60), S(0, 0),
};

// Nothing of theirs attacks or blocks the way to promotion
constexpr S PassedFreePath[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(-1, 15), S(3, 25), S(-2, 43), S(23, 67), S(0, 0),
};

// Only the next square is safe
constexpr S PassedSafeStop[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(-9, 16), S(10, 8), S(9, 23), S(0, 0), S(0, 0),
};

// Something stands right in front of it
constexpr S PassedBlocked[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(-9, 7), S(-3, 6), S(9, -3), S(-19, -21), S(0, 0),
};

// Defended by a pawn, no enemy pawn can chase it
constexpr S KnightOutpost = S(14, 12);

constexpr S BishopOutpost = S(16, 14);

// A knight that can jump to an outpost
constexpr S ReachableOutpost = S(13, 4);

// A pawn right in front shields it
constexpr S MinorBehindPawn = S(4, 14);

// Per own pawn on the bishop's colour
constexpr S BishopPawns = S(-3, -3);

// Sees both center squares of a long diagonal
constexpr S BishopLongDiagonal = S(15, 17);

// Per square away from our king
constexpr S KnightKingDistance = S(-5, -4);

constexpr S BishopKingDistance = S(-5, -2);

// No pawns on the file
constexpr S RookOpenFile = S(17, 10);

// No pawn of ours on the file
constexpr S RookSemiOpenFile = S(12, 3);

constexpr S RookOnQueenFile = S(0, 11);

// Our knight or bishop attacks a pawn, knight, bishop, rook, queen, king
constexpr S ThreatByMinor[6] = {
	S(-1, 16), S(15, 32), S(32, 18), S(42, 7), S(39, 15), S(10, 5),
};

// Our rook attacks a weak pawn, knight, bishop, rook, queen, king
constexpr S ThreatByRook[6] = {
	S(1, 21), S(17, 19), S(20, 23), S(-8, 13), S(19, 5), S(21, 9),
};

// Shut in by its own king (twice when the king can't castle)
constexpr S TrappedRook = S(-17, -7);

// Our king attacks a weak piece
constexpr S ThreatByKing = S(19, 20);

// Weak and undefended (or a piece we attack twice)
constexpr S Hanging = S(14, 21);

// A weak piece only their queen defends
constexpr S WeakQueenProtection = S(3, 11);

// Per square both sides fight over
constexpr S RestrictedPiece = S(4, 0);

// Our safe pawn attacks a piece
constexpr S ThreatBySafePawn = S(54, 15);

// A safe pawn push would attack a piece
constexpr S ThreatByPawnPush = S(14, 12);

// Per safe square a knight could attack their queen from
constexpr S KnightOnQueen = S(7, -6);

constexpr S SliderOnQueen = S(10, -1);

// Per enemy piece the STM can win right away: undefended or attacked by cheaper piece
constexpr S ThreatSideToMove = S(36, 52);

// [distance of the file from the edge][rank of our pawn, 0 = none]: unmoved pawns shelter best
constexpr S Shelter[4][8] = {
	{
		S(-16, 5), S(15, -26), S(16, -22), S(7, -10), S(7, -5), S(2, 9), S(33, 28), S(0, 0),
	},
	{
		S(-6, 3), S(25, -2), S(14, -13), S(-5, -3), S(-4, 5), S(18, 18), S(0, 29), S(0, 0),
	},
	{
		S(-12, -5), S(14, 2), S(-7, 9), S(2, -8), S(4, -7), S(11, -13), S(-12, 22), S(0, 0),
	},
	{
		S(-16, 2), S(0, -13), S(-4, -1), S(-16, 8), S(-14, -1), S(-30, 2), S(-24, -13), S(0, 0),
	},
};

// [distance from the edge][rank of their most advanced pawn, 0 = none]: close is dangerous
constexpr S Storm[4][8] = {
	{
		S(-7, -5), S(8, -27), S(24, -9), S(-11, 12), S(-5, 3), S(1, 4), S(2, -3), S(0, 0),
	},
	{
		S(1, 1), S(6, 23), S(22, 4), S(-6, 15), S(-11, 2), S(8, 4), S(1, 4), S(0, 0),
	},
	{
		S(6, 3), S(7, -30), S(18, 11), S(-6, 12), S(-2, 7), S(-2, 4), S(4, 3), S(0, 0),
	},
	{
		S(0, 9), S(-37, -17), S(-26, -10), S(-10, 14), S(-2, -4), S(10, 3), S(3, -2), S(0, 0),
	},
};

// Their pawn stopped by ours, by its rank: less dangerous
constexpr S BlockedStorm[8] = {
	S(0, 0), S(0, 0), S(-14, -12), S(-1, -5), S(8, 2), S(8, -6), S(4, -10), S(0, 0),
};

// [no pawn of ours on the king's file][no pawn of theirs on it]
constexpr S KingOnFile[2][2] = {
	{
		S(12, 0), S(3, 1),
	},
	{
		S(1, 2), S(-16, -3),
	},
};

// King on a flank without any pawns
constexpr S PawnlessFlank = S(39, -59);

// Per enemy attack on our side near the king
constexpr S FlankAttacks = S(0, 0);

// Per square from our closest pawn (endgame)
constexpr S KingPawnDistance = S(-3, -2);

// Per unit of space (middlegame)
constexpr S Space = S(4, -7);

// King danger weights: knight, bishop, rook, queen attackers, attacks next to the king, weak ring squares,
// safe knight, bishop, rook, queen checks, unsafe checks, no queen, flank attacks, constant
constexpr S Danger[18] = {
	S(38, 167), S(28, 131), S(8, 23), S(16, 94), S(14, -100), S(19, 16), S(91, 115), S(69, 599), S(67, 523), S(50, 262), S(20, 166), S(-191, -160), S(10, -48), S(84, -158),
	S(-3, 56), S(-1, 32), S(-9, 17), S(-7, 6),
};

// Complexity weights: passed pawns, pawns, outflanking, pawns on both flanks, infiltration, pawn endgame,
// almost unwinnable, constant
constexpr int Complexity[8] = { 3, 3, 1, 40, 3, 38, -26, -77 };

// For the side to move
constexpr S Tempo = S(22, 13);

// ------- From Stockfish -------

// An enemy rook or bishop with only one piece between it and our queen
constexpr S WeakQueen = S(-16, 1);

// Unsupported pawn with our pawn right behind it
constexpr S DoubledBehind = S(10, -25);

// Phalanx or supported pawn that has an enemy pawn in front of it on its file, by rank
constexpr S ConnectedOpposed[8] = { S(0, 0), S(-4, 5), S(-6, 6), S(-2, -2), S(-20, -12), S(-22, -21), S(0, 0), S(0, 0) };

// Pawn supported by two pawns
constexpr S Supported2 = S(13, 0);

// Passed pawn with an enemy rook or queen behind it on its file, by rank
constexpr S PassedHeavyBehind[8] = { S(0, 0), S(0, 0), S(0, 0), S(5, -31), S(3, -44), S(-12, -37), S(-23, -49), S(0, 0) };

// Passed pawn whose path and the files next to it are free of enemy pieces and attacks, by rank
constexpr S PassedSpanFree[8] = { S(0, 0), S(0, 0), S(0, 0), S(-1, 9), S(1, 33), S(-8, 81), S(8, 58), S(0, 0) };

// Passed pawn whose stop square we attack or with our rook or queen behind it, by rank
constexpr S PassedDefendedBlock[8] = { S(0, 0), S(0, 0), S(0, 0), S(1, 11), S(3, 25), S(20, 36), S(33, 98), S(0, 0) };
