#pragma once
// ------- TUNED -------
// All the evaluation weights
// S(middlegame, endgame), in centipawns.

// Pawn, knight, bishop, rook, queen
constexpr S PieceValue[5] = {
	S(48, 149), S(311, 405), S(287, 470), S(352, 837), S(915, 1287),
};

// Early and endgame. Raw values so they can be pasted/tweaked easily.
constexpr int RawPSTMid[6][64] =
{
	// Pawn
	{
		  0,   0,   0,   0,   0,   0,   0,   0,
		 -7,   7,  -6,  52,  17,  -8, -18,   9,
		  8,  -3,   2,  57,  34,  18,  13,  -1,
		  3,   3,  -5,   5,   8,   9,   7,  -6,
		-16, -14,  -6,  -3,   3,   0, -10, -19,
		-21, -18, -14, -12,  -8,  -1,   9, -18,
		-21, -12,  -3, -12,  -7,   0,   9, -11,
		  0,   0,   0,   0,   0,   0,   0,   0,
	},
	// Knight
	{
		-97, -33,  -6,   5,  -3, -27,   1, -90,
		 20,  11,  20,  24,  24,  39,  -6, -20,
		 16,  17,  28,  32,  54,   3,  11,   1,
		 15,  10,  12,  23,  15,  17,  12,  14,
		 10,  25,  22,  10,   5,  20,   6,   1,
		 -7, -11,  -5,  -6,   7,  -9,   1, -17,
		-28,   5, -14, -11, -11,  -2, -26, -22,
		-17, -16, -21, -18,  -6, -17, -29,  -4,
	},
	// Bishop
	{
		-27,   3, -15, -12, -20, -15,   1, -21,
		 -3,  -8,  10, -23,  17, -32, -11,   5,
		  2,  14, -18,  18,   1,  41,   2,  21,
		-17,   6,   5,  16,  18,  14,  13,  -8,
		  6,   4,  -4,   4,  13,  11,  10,   3,
		 12,   8,  -8,  -3,   0,  -6,   2,  -6,
		 14,   0,  -5, -12, -12,   2,  -2,   0,
		  0,  13, -14, -16,  -2, -30, -12, -18,
	},
	// Rook
	{
		 15, -26,  10,  16,  -7,   9,   4,   0,
		 -2,  -8,  10,  24,   3,  12,   9,  14,
		-20,  -7,   3,  26,  27,  25,  21, -18,
		 10,  -6,  -4,  16,   7,  -3,  24,  -2,
		-13,   2, -11,   1,  -9,   3,  -6,  -7,
		-15,  -4,  -3,  -2,  11,   3,  -8, -12,
		-31,  -8,  -3,   7,  10,  10,  -7, -33,
		-18, -11, -11,   2,   6,  -8, -20,  -4,
	},
	// Queen
	{
		-11,  -4,   6,  11,  -1,  10, -16,   0,
		 -1,  -7,  11,   1, -15,   8,  10,   3,
		  1,  -4,   8,  15,  11,   9,  -2,   6,
		-10,   2,   2,   3,   3,  13,  -4,   5,
		  0,  -5,   3,  -8,  -3,   0,  10,   6,
		-10,   1,  -7,  -1,  -2,   4,   8,   0,
		 -1,   2,   4,   3,   6,   3,   3,   9,
		 -7, -12,  -6,  -4,  -6, -14, -28, -11,
	},
	// King
	{
		 -3,   2,   1,   0,   2,   0,  14,   2,
		  2,  14,   4,   8,   0,   7,   2,   4,
		  7,   1,  12,  21,  -2,  14,   5,  -1,
		 -9,  11,   1,   5,  -1,  -3,   1,  -8,
		-20,  -3,  -4,  -3,  -6,   4, -18,  -2,
		  4,   1, -13, -33, -20, -25,   0,  -6,
		-16,   1, -16, -27,  -9, -19,  12,  16,
		-11,   9,  19,  -8,  28,   0,  29,  23,
	},
};
constexpr int RawPSTEnd[6][64] =
{
	// Pawn
	{
		  0,   0,   0,   0,   0,   0,   0,   0,
		 10,  39,  19,  29,  14, -16, -28,  42,
		 15,  43,  36, -17,  -3,   9,  30,  19,
		  5,  -6,   7, -12, -10, -10,   3,  13,
		 -4,  -2, -23, -18, -28, -19, -13,  -7,
		-12, -14, -19,  -5, -17, -27, -17, -10,
		 -3,   1,   4,   6,  18,  -6,  -8,  -6,
		  0,   0,   0,   0,   0,   0,   0,   0,
	},
	// Knight
	{
		-18,   6,  20,   4,  14, -11,  -6, -24,
		 -9,  -3,  21,   2,  14,  15, -29,  20,
		-14,  -1,   5,  10,   9,  18,  -9,   7,
		 16,   9,   5,  12,  13,   9, -10,   4,
		 -3,  -8,   5,  10,  14,   6,   0,  12,
		-10,  -4,  -3,  -3,  -8, -11, -20,   6,
		  1,   6,  -4,  -9, -14, -18,  -3, -10,
		 -1, -20,  -2,  -2,   7,   5, -15,  -7,
	},
	// Bishop
	{
		  0,   1, -13,  24, -14,   4,  24,  -6,
		  2, -20,   7,  -2,  15,  19,  -8,  10,
		 -4,  16,  10,   5,  11,   4,  -8, -29,
		 21,   7,   0,  15,   6,  -6,  -5,  -8,
		-10,   3,  13,  20,  11,   5, -24, -10,
		 -2,  11,   4,   4,  11, -19,   5, -14,
		  8, -24,   1,   4,  -3, -14, -29, -29,
		  9,   1, -14,  -8,  17,   5,  -5,  -8,
	},
	// Rook
	{
		 -3,  31,  13,  18,  16,  22,   7,   7,
		 -1,  15,   8,   1,   1,  -1,   6,  10,
		 16,   8,  -2,   0,  -9, -11,  -7,  16,
		  5,   6,  12,  11,   1,  16,  15,   6,
		  1,   4,  14,   2,   3,  11,  10,  -6,
		  4,   6,  -5, -10, -31,  -4,  -3, -17,
		 -7,  -9,  -6, -17,  -8, -21,  -7,   7,
		 -8, -15,  -6, -16, -28, -17, -10, -43,
	},
	// Queen
	{
		 -5,   6,   5,   3,  -8,  14, -18,   7,
		 -5,  -1,  12,  -1,  12,  19,   6,  17,
		 -4,  14,  13,  -3,   2,   9,  17,  -2,
		 -9,  14,  25,  13,  20,   2,  21,   4,
		  7,  11,   8,   7,  14,   9,  12,  15,
		 -7,  -5,   1,  11,  -3,  12, -10, -10,
		 -3, -22, -18, -18, -13, -27, -17,  -6,
		-25,   0, -23, -21,  -9, -32, -15, -23,
	},
	// King
	{
		 -5,   8,   5,  -4,  -1,   7,  29,   2,
		 -2,  33,   9,   6,  12,  39,  21,   7,
		 10,  24,  35,  28,  22,  35,  52,  -7,
		 12,   4,  19,   8,  17,  25,  28,  -1,
		 -3,  18,   1,  -2,   8,   9,  17,   0,
		-18,  -1,  -8,  -2,  -8,  -4,  -9, -17,
		-16,  -7, -21,  -9, -24, -17, -17, -35,
		-11, -26, -30, -32, -63, -43, -40, -67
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
	S(-18, -14), S(-33, -33), S(-15, -25), S(-8, -1), S(-1, 5), S(3, 18), S(8, 15), S(10, 17),
	S(10, 16),
};

// Gains an amount per square
constexpr S MobilityBishop[14] = {
	S(-55, -5), S(-34, -19), S(-17, -19), S(-10, -8), S(-4, -4), S(0, 5), S(2, 5), S(3, 7),
	S(3, 13), S(6, 10), S(11, 7), S(16, -2), S(0, 11), S(2, -2),
};

constexpr S MobilityRook[15] = {
	S(-52, -33), S(-23, -36), S(-6, -23), S(-6, -18), S(-7, -3), S(-4, -2), S(-3, 2), S(0, 5),
	S(2, 9), S(6, 13), S(8, 16), S(10, 16), S(13, 24), S(22, 18), S(32, 11),
};

// How many squares available
constexpr S MobilityQueen[28] = {
	S(0, 0), S(-8, 5), S(-13, 1), S(-12, -4), S(-4, -7), S(-5, -20), S(-7, -12), S(-2, -26),
	S(0, -24), S(1, -6), S(3, 4), S(5, 1), S(4, 11), S(8, 6), S(6, 7), S(1, 30),
	S(0, 11), S(5, 10), S(5, 24), S(4, 18), S(13, -1), S(9, 3), S(15, -2), S(-2, -1),
	S(-7, -3), S(-12, -12), S(-3, -9), S(-5, -7),
};

// Material imbalance: what pieces are worth together, in 1/16 centipawn (16 = 1 centipawn).
// Row = one of our piece types, column = the type it pairs with: the bishop pair (1 if we have two bishops),
// pawns, knights, bishops, rooks, queens. A pair counts (number of row pieces) x (number of column pieces).
// ImbalanceOurs pairs our pieces with our own (the diagonal pairs a type with itself), ImbalanceTheirs with
// theirs. Only the entries left of the diagonal, and in Ours the diagonal itself, are used; the rest stay 0.
constexpr S ImbalanceOurs[6][6] = {
	//  pair           pawn           knight         bishop         rook           queen
	{ S(371, 519),   S(0, 0),       S(0, 0),       S(0, 0),       S(0, 0),       S(0, 0)       }, // Bishop pair
	{ S(-56, 56),    S(67, -21),    S(0, 0),       S(0, 0),       S(0, 0),       S(0, 0)       }, // Pawn
	{ S(-49, -180),  S(115, 250),   S(-19, -16),   S(0, 0),       S(0, 0),       S(0, 0)       }, // Knight
	{ S(-11, 71),    S(119, 145),   S(11, 34),     S(-109, 26),   S(0, 0),       S(0, 0)       }, // Bishop
	{ S(190, -87),   S(83, 121),    S(192, -133),  S(218, -94),   S(198, -344),  S(0, 0)       }, // Rook
	{ S(-75, 74),    S(125, 298),   S(-65, -106),  S(-114, -145), S(-566, -173), S(-103, -84)  }, // Queen
};

constexpr S ImbalanceTheirs[6][6] = {
	//  pair          pawn          knight        bishop        rook          queen
	{ S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0)      }, // Bishop pair
	{ S(38, -79),   S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0)      }, // Pawn
	{ S(-10, -111), S(98, 176),   S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0)      }, // Knight
	{ S(-251, 372), S(132, 120),  S(156, -169), S(0, 0),      S(0, 0),      S(0, 0)      }, // Bishop
	{ S(-62, -292), S(125, 144),  S(-14, 93),   S(-38, -103), S(0, 0),      S(0, 0)      }, // Rook
	{ S(-55, -86),  S(245, 622),  S(257, 465),  S(-32, 424),  S(-201, 406), S(0, 0)      }, // Queen
};

// Two bishops, more in the endgame
constexpr S BishopPair = S(30, 63);

// Per knight per own pawn: knights like closed positions
constexpr S KnightPawns = S(3, 10);

// Per rook per own pawn: rooks like open positions
constexpr S RookPawns = S(5, -8);

// No pawn of ours on a neighbouring file
constexpr S Isolated = S(-1, -10);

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
	S(0, 0), S(5, -6), S(5, 4), S(8, 5), S(15, 26), S(56, 76), S(13, 33), S(0, 0),
};

// Defended by a pawn of ours, by rank
constexpr S Supported[8] = {
	S(0, 0), S(0, 0), S(13, 7), S(8, 9), S(16, 21), S(36, 40), S(44, 72), S(0, 0),
};

// Passed pawn, by rank
constexpr S PassedRank[8] = {
	S(0, 0), S(-7, 15), S(-11, 18), S(-32, 47), S(21, 61), S(36, 47), S(47, 108), S(0, 0),
};

// Passed pawn by rank, per square our king is from the square in front of it
constexpr S PassedOurKing[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(7, -16), S(1, -22), S(-3, -15), S(7, -23), S(0, 0),
};

// Per square their king is from it
constexpr S PassedTheirKing[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(1, 13), S(-3, 22), S(-1, 37), S(1, 61), S(0, 0),
};

// Nothing of theirs attacks or blocks the way to promotion
constexpr S PassedFreePath[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(-2, 11), S(-2, 33), S(-16, 65), S(20, 66), S(0, 0),
};

// Only the next square is safe
constexpr S PassedSafeStop[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(-9, 11), S(7, 9), S(15, 16), S(0, 0), S(0, 0),
};

// Something stands right in front of it
constexpr S PassedBlocked[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(-9, -4), S(-12, -1), S(-1, -15), S(-36, -36), S(0, 0),
};

// Defended by a pawn, no enemy pawn can chase it
constexpr S KnightOutpost = S(12, 7);

constexpr S BishopOutpost = S(12, 10);

// A knight that can jump to an outpost
constexpr S ReachableOutpost = S(14, 3);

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

constexpr S RookOnQueenFile = S(3, 11);

// Our knight or bishop attacks a pawn, knight, bishop, rook, queen, king
constexpr S ThreatByMinor[6] = {
	S(-1, 15), S(15, 31), S(32, 17), S(42, 6), S(38, 15), S(10, 5),
};

// Our rook attacks a weak pawn, knight, bishop, rook, queen, king
constexpr S ThreatByRook[6] = {
	S(1, 20), S(17, 21), S(20, 24), S(-8, 15), S(16, 2), S(21, 9),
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
constexpr S ThreatBySafePawn = S(53, 16);

// A safe pawn push would attack a piece
constexpr S ThreatByPawnPush = S(15, 13);

// Per safe square a knight could attack their queen from
constexpr S KnightOnQueen = S(7, -6);

constexpr S SliderOnQueen = S(10, -1);

// Per enemy piece the STM can win right away: undefended or attacked by cheaper piece
constexpr S ThreatSideToMove = S(36, 52);

// [distance of the file from the edge][rank of our pawn, 0 = none]: unmoved pawns shelter best
constexpr S Shelter[4][8] = {
	{
		S(-20, 4), S(16, -29), S(18, -23), S(7, -12), S(8, -4), S(0, 17), S(33, 30), S(0, 0),
	},
	{
		S(-8, 3), S(27, -5), S(17, -15), S(-4, -5), S(-8, 8), S(20, 30), S(1, 27), S(0, 0),
	},
	{
		S(-15, -6), S(17, 0), S(-9, 9), S(3, -10), S(2, -5), S(14, -11), S(-10, 22), S(0, 0),
	},
	{
		S(-19, 0), S(1, -15), S(-3, -4), S(-15, 5), S(-14, -1), S(-34, 5), S(-24, -17), S(0, 0),
	},
};

// [distance from the edge][rank of their most advanced pawn, 0 = none]: close is dangerous
constexpr S Storm[4][8] = {
	{
		S(-7, -4), S(7, -23), S(16, -10), S(-11, 8), S(-4, 2), S(1, 5), S(3, -2), S(0, 0),
	},
	{
		S(3, 0), S(10, 22), S(21, 10), S(-6, 14), S(-12, 5), S(9, 5), S(1, 4), S(0, 0),
	},
	{
		S(10, 2), S(5, -25), S(11, 7), S(-1, 6), S(1, 6), S(0, 3), S(6, 3), S(0, 0),
	},
	{
		S(0, 11), S(-40, -14), S(-40, -11), S(-15, 14), S(0, -2), S(14, 4), S(5, -2), S(0, 0),
	},
};

// Their pawn stopped by ours, by its rank: less dangerous
constexpr S BlockedStorm[8] = {
	S(0, 0), S(0, 0), S(-9, -14), S(0, -4), S(10, 2), S(11, -9), S(3, -13), S(0, 0),
};

// [no pawn of ours on the king's file][no pawn of theirs on it]
constexpr S KingOnFile[2][2] = {
	{
		S(15, -1), S(5, 0),
	},
	{
		S(1, 2), S(-21, -1),
	},
};

// King on a flank without any pawns
constexpr S PawnlessFlank = S(46, -61);

// Per enemy attack on our side near the king
constexpr S FlankAttacks = S(0, 0);

// Per square from our closest pawn (endgame)
constexpr S KingPawnDistance = S(-3, -3);

// Per unit of space (middlegame)
constexpr S Space = S(4, -5);

// King danger weights: knight, bishop, rook, queen attackers, attacks next to the king, weak ring squares,
// safe knight, bishop, rook, queen checks, unsafe checks, no queen, flank attacks, constant
constexpr S Danger[14] = {
	S(33, 151), S(21, 130), S(9, 54), S(16, 134), S(15, -72), S(24, 32), S(107, 53), S(79, 552), S(81, 476), S(58, 341), S(26, 152), S(-160, -250), S(8, 34), S(-78, -236),
};

// Complexity weights: passed pawns, pawns, outflanking, pawns on both flanks, infiltration, pawn endgame,
// almost unwinnable, constant
constexpr int Complexity[8] = { 4, 4, 1, 41, 7, 41, -23, -86 };

// For the side to move
constexpr S Tempo = S(22, 13);
