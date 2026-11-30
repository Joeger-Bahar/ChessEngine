#pragma once
// ------- TUNED -------
// All the evaluation weights
// S(middlegame, endgame), in centipawns.

// Pawn, knight, bishop, rook, queen
constexpr S PieceValue[5] = {
	S(67, 136), S(355, 432), S(394, 483), S(444, 828), S(990, 1504),
};

// Early and endgame. Raw values so they can be pasted/tweaked easily.
constexpr int RawPSTMid[6][64] =
{
	// Pawn
	{
		  0,   0,   0,   0,   0,   0,  0,   0,
		 -8, 10,  -8,  51,  17, -8, -17, 11,
		 8,   -3,  4,  57,  34,  18, 11, -1,
		3,  4,   -3,  6,  7,  9, 6, -5,
		-16,  -15,  -6,  -4,  2,   -1, -10, -17,
		-21,  -19,  -14, -12,   -9,   -2, 8, -17,
		-21,  -12, -3, -11, -7,  0, 9, -10,
		  0,   0,   0,   0,   0,   0,  0,   0,
	},
	// Knight
	{
		-95, -34, -10, 2,  -2, -27, -1, -88,
		 18, 13,  21,  24,  24,  37,   -9,  -19,
		 16,  17,  29,  32,  55, 7,  11,   1,
		  15,  12,  12,  23,  15,  17,  13,   15,
		 12,   24,  22,  12,  5,  21,  9,   2,
		 -6,  -10,  -4,  -5,  8,  -8,  2,  -15,
		 -26, 3, -13,  -10,  -9,  -1, -24,  -21,
		-16, -16, -21, -16, -4, -15, -28,  -4,
	},
	// Bishop
	{
		-24,   0, -14, -13, -23, -17,   2,  -23,
		-6,  -9, 12, -22,  18,  -31,  -12, 6,
		2,  13,  -16,  19,  5,  40,  1,  21,
		 -17,   7,  8,  19,  19,  16,   15,  -7,
		 8,  4,  -1,  6,  15,  12,  11,   6,
		  12,  9,  -6,  -1,  1,  -4,  3,  -3,
		  15,  1,  -3,   -10,   -10,  4,  1,   2,
		0,  15, -13, -13, -1, -28, -10, -17,
	},
	// Rook
	{
		  12,  -28,  9,  15, -9,  7,  3,  -2,
		 -3,  -8,  11,  26, 1, 16,  9,  17,
		 -22,  -7,  3,  25, 27, 24,  18,  -18,
		12, -6,   -5,  14, 5, -3,  21, -3,
		-11, 3, -10,  1,  -7, 3,   -8, -6,
		-15, -4, -2, -2,  12,  4,  -7, -11,
		-30, -7, -3,  7, 10, 11,  -7, -33,
		-17, -11,   -10,  3, 6,  -7, -19, -3,
	},
	// Queen
	{
		-8,   -1,  4,  10,  1,  7,  -10,  2,
		-3, -7,  11,   1, -14,  10,  9,  3,
		2, -4,   7,   14,  11,  8,  -4,  5,
		-9, 1, 4, 3,  3,  15,  -4,   5,
		 0, -5,  3, -9,  -3,  0,   9,  6,
		-10,   0, -7,  -2,  -3,   4,  6,   1,
		-1,  3,  4,   3,   6,  3,  3,   8,
		 -10, -13,  -6,  -4, -7, -14, -31, -9,
	},
	// King
	{
		-3,  1,  1, 1, 2, 0,   14,  2,
		 1,  14, 5,  8,  -1,  7, 2, 4,
		 8,  0,   14, 21, -4,   14,  6, -2,
		-11, 10, 2, 4, 0, 0, 2, -5,
		-18,  -7, -5, -6, -4, 9, -21, -4,
		4, 0, -14, -32, -23, -26, 1, -4,
		  -16,   0,  -17, -26, -8, -19,   13,   16,
		-7,  9,  18, -8,   29, -1,  28,  23,
	},
};
constexpr int RawPSTEnd[6][64] =
{
	// Pawn
	{
		  0,   0,   0,   0,   0,   0,   0,   0,
		11, 40, 15, 28, 11, -15, -26, 42,
		 15, 43,  35,  -18,  -2,  8,  34,  20,
		 5,  -6,  5,   -13,  -10,   -7,  4,  13,
		 -3,   -2,  -21,  -19,  -27,  -16,   -11,  -7,
		  -10,   -12,  -19,   -6,   -17,  -24,  -15,  -9,
		 -2,   0,   4,  3,  16,   -6,   -8,  -5,
		  0,   0,   0,   0,   0,   0,   0,   0,
	},
	// Knight
	{
		-16, 6, 21, 2, 12, -12, -6, -24,
		-7,  -1, 21,  3,  12, 11, -27, 19,
		-13, 1,  8,   10,  8,  17, -9, 4,
		16,   8,  5,  12,  12,  11,   -10, 3,
		-4,  -4,  6,  9,  14,  5,   2, 10,
		-8,  -4,  -4,  -2,  -6,  -9, -20, 7,
		2, 8, -1,  -8,  -12, -19, -9, -9,
		-2, -17, 3, 1, 7, 5, -15, -10,
	},
	// Bishop
	{
		-6, -2, -11,  21, -14,  3, 24, -8,
		 -2,  -16,   7, -2, 13, 21,  -10, 12,
		  -4,  14,   12,  6, 12,   7,   -9,   -31,
		 23,   9,  0,   18, 8,  -1,   -7,   -11,
		 -7,   4,  14,  19,  12,  8,  -20,  -11,
		-2,  13,   4,  6, 10,   -15,  5, -12,
		7, -23,  1,  4,  -1,  -17, -26, -28,
		9,  1, -11,  -9, 16, 5,  -8, -6,
	},
	// Rook
	{
		  -3, 34, 13, 18, 15,  24,   6,   9,
		0, 15, 7, -1, 4,   -1,   7,   8,
		 18,  7,  -1,  -1,  -6,  -10,  -1,  16,
		 4,  8, 12,  14,  2,   16,  18,   6,
		 2,  5,  12,  4, 3,  9,  12, -5,
		7,  6, -4, -10, -31, -5,  -6, -19,
		-6, -10,  -4,  -16, -8,  -21, -10,  6,
		-8,  -15,  -8, -17, -27, -16,   -11, -41,
	},
	// Queen
	{
		-5,  6,  7,  6,  -14,  12,  -15,  6,
		-7,  -4,  13,  -2,  15,  18,  4,   14,
		-3,   16,   14,  1,  -1,  11,  17,   -6,
		  -11,  13,  22,  14,  23,  -2,  21,  4,
		7,  10,  7,  10,  17,  11,  11,  12,
		-8, -2,  0,   15,   2,  13,  -8,   -6,
		-3, -24, -16, -19, -12, -29, -18, -4,
		-24, 3, -22, -20,  -9, -35, -16, -22,
	},
	// King
	{
		-8, 8, 7, -1, -1,  5,   30, 3,
		-4,  32,  9,  6,  10,  37,  18,  5,
		 10,  24,  34,  26,  22,  34,  51,  -6,
		 15,  6,  17,  8,  18,  26,  27,   1,
		-4,  19,  2,  0,  7,  6,   15, 1,
		-14,  1,  -6,  -3,  -7,  -3,   -9,  -19,
		-18, -6,   -20,  -10,  -24,   -16,  -19, -35,
		-10, -26, -30, -32, -62, -41, -40, -65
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
	S(-14, -12), S(-29, -27), S(-11, -20), S(-4, 1), S(3, 6), S(7, 19), S(12, 16), S(14, 18),
	S(14, 15),
};

// Gains an amount per square
constexpr S MobilityBishop[14] = {
	S(-48, -7), S(-27, -16), S(-11, -14), S(-4, -5), S(2, -2), S(6, 8), S(8, 7), S(9, 7),
	S(9, 14), S(11, 9), S(16, 7), S(18, -3), S(2, 12), S(1, -3),
};

constexpr S MobilityRook[15] = {
	S(-51, -36), S(-21, -35), S(-6, -18), S(-5, -14), S(-7, -1), S(-4, -1), S(-3, 4), S(0, 6),
	S(2, 10), S(6, 14), S(7, 18), S(8, 19), S(11, 28), S(21, 20), S(30, 16),
};

// How many squares available
constexpr S MobilityQueen[28] = {
	S(2, 1), S(-10, 3), S(-15, 0), S(-12, -3), S(-3, -5), S(-5, -20), S(-7, -8), S(-2, -24),
	S(0, -23), S(0, -4), S(3, 5), S(5, 3), S(3, 15), S(7, 7), S(6, 10), S(1, 31),
	S(0, 12), S(7, 8), S(4, 24), S(4, 19), S(12, 0), S(11, -3), S(14, -4), S(-1, -5),
	S(-7, -4), S(-11, -12), S(-2, -9), S(-6, -8),
};

// Material imbalance: what pieces are worth together, in 1/16 centipawn (16 = 1 centipawn).
// Row = one of our piece types, column = the type it pairs with: the bishop pair (1 if we have two bishops),
// pawns, knights, bishops, rooks, queens. A pair counts (number of row pieces) x (number of column pieces).
// ImbalanceOurs pairs our pieces with our own (the diagonal pairs a type with itself), ImbalanceTheirs with
// theirs. Only the entries left of the diagonal, and in Ours the diagonal itself, are used; the rest stay 0.
constexpr S ImbalanceOurs[6][6] = {
	//  pair           pawn           knight         bishop         rook           queen
	{ S(400, 616),   S(0, 0),       S(0, 0),       S(0, 0),       S(0, 0),       S(0, 0)       }, // Bishop pair
	{ S(-55, 46),    S(66, -28),    S(0, 0),       S(0, 0),       S(0, 0),       S(0, 0)       }, // Pawn
	{ S(-65, -167),  S(121, 225),   S(-9, -14),    S(0, 0),       S(0, 0),       S(0, 0)       }, // Knight
	{ S(-3, 62),     S(123, 122),   S(55, 53),     S(-60, 28),    S(0, 0),       S(0, 0)       }, // Bishop
	{ S(192, -53),   S(86, 85),     S(205, -74),   S(263, -17),   S(130, -233),  S(0, 0)       }, // Rook
	{ S(-49, 69),    S(88, 258),    S(-34, -38),   S(-24, -31),   S(-360, -238), S(-94, -77)   }, // Queen
};

constexpr S ImbalanceTheirs[6][6] = {
	//  pair          pawn          knight        bishop        rook          queen
	{ S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0)      }, // Bishop pair
	{ S(44, -78),   S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0)      }, // Pawn
	{ S(-19, -97),  S(99, 148),   S(0, 0),      S(0, 0),      S(0, 0),      S(0, 0)      }, // Knight
	{ S(-228, 369), S(137, 86),   S(151, -155), S(0, 0),      S(0, 0),      S(0, 0)      }, // Bishop
	{ S(-45, -262), S(122, 91),   S(-22, 58),   S(-66, -150), S(0, 0),      S(0, 0)      }, // Rook
	{ S(-45, -50),  S(192, 566),  S(208, 443),  S(-74, 328),  S(-197, 349), S(0, 0)      }, // Queen
};

// Two bishops, more in the endgame
constexpr S BishopPair = S(30, 63);

// Per knight per own pawn: knights like closed positions
constexpr S KnightPawns = S(3, 10);

// Per rook per own pawn: rooks like open positions
constexpr S RookPawns = S(5, -8);

// No pawn of ours on a neighbouring file
constexpr S Isolated = S(-2, -10);

// Another of our pawns in front of it
constexpr S Doubled = S(-7, -22);

// Can't be supported and can't safely advance
constexpr S Backward = S(6, -15);

// Isolated or backward on a half-open file
constexpr S WeakUnopposed = S(-10, -5);

// By rank (index = rank - 1 from our side): stuck far up the board, it can't support the attack
constexpr S BlockedPawn[8] = {
	S(0, 0), S(-2, 15), S(2, 8), S(0, 0), S(-3, -8), S(2, -15), S(0, 0), S(0, 0),
};

// A pawn of ours beside it, by rank
constexpr S Phalanx[8] = {
	S(0, 0), S(5, -5), S(5, 4), S(8, 4), S(15, 25), S(61, 71), S(13, 29), S(0, 0),
};

// Defended by a pawn of ours, by rank
constexpr S Supported[8] = {
	S(0, 0), S(0, 0), S(14, 6), S(9, 7), S(16, 20), S(37, 40), S(43, 74), S(0, 0),
};

// Passed pawn, by rank
constexpr S PassedRank[8] = {
	S(0, 0), S(-10, 16), S(-17, 22), S(-28, 48), S(26, 61), S(38, 50), S(48, 106), S(0, 0),
};

// Passed pawn by rank, per square our king is from the square in front of it
constexpr S PassedOurKing[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(7, -16), S(0, -22), S(-4, -16), S(6, -23), S(0, 0),
};

// Per square their king is from it
constexpr S PassedTheirKing[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(-1, 13), S(-4, 23), S(-1, 36), S(3, 60), S(0, 0),
};

// Nothing of theirs attacks or blocks the way to promotion
constexpr S PassedFreePath[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(-3, 13), S(-2, 32), S(-15, 64), S(20, 67), S(0, 0),
};

// Only the next square is safe
constexpr S PassedSafeStop[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(-10, 11), S(9, 8), S(12, 18), S(0, 0), S(0, 0),
};

// Something stands right in front of it
constexpr S PassedBlocked[8] = {
	S(0, 0), S(0, 0), S(0, 0), S(-9, -5), S(-12, 0), S(-2, -15), S(-36, -34), S(0, 0),
};

// Defended by a pawn, no enemy pawn can chase it
constexpr S KnightOutpost = S(13, 6);

constexpr S BishopOutpost = S(11, 9);

// A knight that can jump to an outpost
constexpr S ReachableOutpost = S(14, 2);

// A pawn right in front shields it
constexpr S MinorBehindPawn = S(5, 15);

// Per own pawn on the bishop's colour
constexpr S BishopPawns = S(-2, -1);

// Sees both center squares of a long diagonal
constexpr S BishopLongDiagonal = S(14, 14);

// Per square away from our king
constexpr S KnightKingDistance = S(-5, -3);

constexpr S BishopKingDistance = S(-5, -2);

// No pawns on the file
constexpr S RookOpenFile = S(18, 1);

// No pawn of ours on the file
constexpr S RookSemiOpenFile = S(11, 4);

constexpr S RookOnQueenFile = S(3, 12);

// Our knight or bishop attacks a pawn, knight, bishop, rook, queen, king
constexpr S ThreatByMinor[6] = {
	S(-1, 15), S(15, 27), S(31, 20), S(51, 5), S(34, 18), S(13, 5),
};

// Our rook attacks a weak pawn, knight, bishop, rook, queen, king
constexpr S ThreatByRook[6] = {
	S(1, 18), S(15, 24), S(20, 22), S(-8, 17), S(14, 2), S(20, 9),
};

// Shut in by its own king (twice when the king can't castle)
constexpr S TrappedRook = S(-17, -6);

// Our king attacks a weak piece
constexpr S ThreatByKing = S(18, 21);

// Weak and undefended (or a piece we attack twice)
constexpr S Hanging = S(16, 22);

// A weak piece only their queen defends
constexpr S WeakQueenProtection = S(4, 10);

// Per square both sides fight over
constexpr S RestrictedPiece = S(4, 0);

// Our safe pawn attacks a piece
constexpr S ThreatBySafePawn = S(58, 19);

// A safe pawn push would attack a piece
constexpr S ThreatByPawnPush = S(15, 13);

// Per safe square a knight could attack their queen from
constexpr S KnightOnQueen = S(7, -2);

constexpr S SliderOnQueen = S(11, -3);

// Per enemy piece the STM can win right away: undefended or attacked by cheaper piece
constexpr S ThreatSideToMove = S(36, 53);

// [distance of the file from the edge][rank of our pawn, 0 = none]: unmoved pawns shelter best
constexpr S Shelter[4][8] = {
	{
		S(-19, 3), S(16, -28), S(17, -22), S(7, -13), S(9, -4), S(-1, 15), S(34, 30), S(0, 0),
	},
	{
		S(-7, 2), S(28, -5), S(18, -14), S(-3, -5), S(-8, 9), S(21, 30), S(0, 26), S(0, 0),
	},
	{
		S(-15, -7), S(17, 0), S(-8, 8), S(4, -10), S(2, -5), S(12, -8), S(-11, 22), S(0, 0),
	},
	{
		S(-20, 0), S(1, -11), S(-4, -3), S(-16, 4), S(-16, -1), S(-32, 3), S(-24, -17), S(0, 0),
	},
};

// [distance from the edge][rank of their most advanced pawn, 0 = none]: close is dangerous
constexpr S Storm[4][8] = {
	{
		S(-9, -3), S(6, -26), S(16, -11), S(-11, 10), S(-5, 3), S(0, 7), S(1, 0), S(0, 0),
	},
	{
		S(3, -1), S(10, 24), S(23, 8), S(-5, 14), S(-12, 5), S(8, 5), S(0, 3), S(0, 0),
	},
	{
		S(10, 2), S(6, -29), S(11, 7), S(-1, 8), S(3, 5), S(0, 3), S(6, 4), S(0, 0),
	},
	{
		S(0, 10), S(-43, -17), S(-40, -10), S(-13, 13), S(0, -1), S(13, 4), S(5, -1), S(0, 0),
	},
};

// Their pawn stopped by ours, by its rank: less dangerous
constexpr S BlockedStorm[8] = {
	S(0, 0), S(0, 0), S(-9, -14), S(0, -4), S(10, 2), S(12, -9), S(4, -14), S(0, 0),
};

// [no pawn of ours on the king's file][no pawn of theirs on it]
constexpr S KingOnFile[2][2] = {
	{
		S(15, -2), S(5, 1),
	},
	{
		S(2, 2), S(-22, -1),
	},
};

// King on a flank without any pawns
constexpr S PawnlessFlank = S(40, -58);

// Per enemy attack on our side near the king
constexpr S FlankAttacks = S(-1, 0);

// Per square from our closest pawn (endgame)
constexpr S KingPawnDistance = S(-3, -3);

// Per unit of space (middlegame)
constexpr S Space = S(4, -7);

// King danger weights: knight, bishop, rook, queen attackers, attacks next to the king, weak ring squares,
// safe knight, bishop, rook, queen checks, unsafe checks, no queen, flank attacks, constant
constexpr S Danger[14] = {
	S(34, 127), S(20, 75), S(12, 42), S(17, 82), S(15, -57), S(24, 34), S(107, 1), S(78, 500), S(86, 449), S(60, 284), S(26, 135), S(-171, -191), S(8, 23), S(-77, -149),
};

// Complexity weights: passed pawns, pawns, outflanking, pawns on both flanks, infiltration, pawn endgame,
// almost unwinnable, constant
constexpr int Complexity[8] = { 4, 5, 1, 29, 5, 39, -35, -74 };

// For the side to move
constexpr S Tempo = S(24, 13);
