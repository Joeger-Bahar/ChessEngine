#pragma once
// All the evaluation weights
// S(middlegame, endgame), in centipawns.

// Pawn, knight, bishop, rook, queen
constexpr S PieceValue[5] = {
	S(100, 100), S(320, 320), S(330, 330), S(500, 500), S(900, 900),
};

// Early and endgame. Raw values so they can be pasted/tweaked easily.
constexpr int RawPSTMid[6][64] =
{
	// Pawn
	{
		  0,   0,   0,   0,   0,   0,   0,   0,
		 50,  50,  50,  50,  50,  50,  50,  50,
		 10,  10,  20,  30,  30,  20,  10,  10,
		  5,   5,  10,  25,  25,  10,   5,   5,
		  0,   0,   0,  20,  20,   0,   0,   0,
		  5,  -5, -10,   0,   0, -10,  -5,   5,
		  5,  10,  10, -20, -20,  10,  10,   5,
		  0,   0,   0,   0,   0,   0,   0,   0,
	},
	// Knight
	{
		-50, -40, -30, -30, -30, -30, -40, -50,
		-40, -20,   0,   0,   0,   0, -20, -40,
		-30,   0,  10,  15,  15,  10,   0, -30,
		-30,   5,  15,  20,  20,  15,   5, -30,
		-30,   0,  15,  20,  20,  15,   0, -30,
		-30,   5,  10,  15,  15,  10,   5, -30,
		-40, -20,   0,   5,   5,   0, -20, -40,
		-50, -40, -30, -30, -30, -30, -40, -50,
	},
	// Bishop
	{
		-20, -10, -10, -10, -10, -10, -10, -20,
		-10,   0,   0,   0,   0,   0,   0, -10,
		-10,   0,   5,  10,  10,   5,   0, -10,
		-10,   5,   5,  10,  10,   5,   5, -10,
		-10,   0,  10,  10,  10,  10,   0, -10,
		-10,  10,  10,  10,  10,  10,  10, -10,
		-10,   5,   0,   0,   0,   0,   5, -10,
		-20, -10, -10, -10, -10, -10, -10, -20,
	},
	// Rook
	{
		  0,   0,   0,   0,   0,   0,   0,   0,
		  5,  10,  10,  10,  10,  10,  10,   5,
		 -5,   0,   0,   0,   0,   0,   0,  -5,
		 -5,   0,   0,   0,   0,   0,   0,  -5,
		 -5,   0,   0,   0,   0,   0,   0,  -5,
		 -5,   0,   0,   0,   0,   0,   0,  -5,
		 -5,   0,   0,   0,   0,   0,   0,  -5,
		  0,   0,   0,   5,   5,   0,   0,   0,
	},
	// Queen
	{
		-20, -10, -10,  -5,  -5, -10, -10, -20,
		-10,   0,   0,   0,   0,   0,   0, -10,
		-10,   0,   5,   5,   5,   5,   0, -10,
		 -5,   0,   5,   5,   5,   5,   0,  -5,
		  0,   0,   5,   5,   5,   5,   0,  -5,
		-10,   5,   5,   5,   5,   5,   0, -10,
		-10,   0,   5,   0,   0,   0,   0, -10,
		-20, -10, -10,  -5,  -5, -10, -10, -20,
	},
	// King
	{
		-30, -40, -40, -50, -50, -40, -40, -30,
		-30, -40, -40, -50, -50, -40, -40, -30,
		-30, -40, -40, -50, -50, -40, -40, -30,
		-30, -40, -40, -50, -50, -40, -40, -30,
		-20, -30, -30, -40, -40, -30, -30, -20,
		-10, -20, -20, -20, -20, -20, -20, -10,
		 20,  20,   0,   0,   0,   0,  20,  20,
		 20,  30,  10,   0,   0,  10,  30,  20,
	},
};
constexpr int RawPSTEnd[6][64] =
{
	// Pawn
	{
		  0,   0,   0,   0,   0,   0,   0,   0,
		 50,  50,  50,  50,  50,  50,  50,  50,
		 30,  30,  30,  30,  30,  30,  30,  30,
		 15,  15,  15,  15,  15,  15,  15,  15,
		  5,   5,   5,   5,   5,   5,   5,   5,
		  0,   0,   0,   0,   0,   0,   0,   0,
		  0,   0,   0,   0,   0,   0,   0,   0,
		  0,   0,   0,   0,   0,   0,   0,   0,
	},
	// Knight
	{
		-50, -40, -30, -30, -30, -30, -40, -50,
		-40, -20,   0,   0,   0,   0, -20, -40,
		-30,   0,  10,  15,  15,  10,   0, -30,
		-30,   5,  15,  20,  20,  15,   5, -30,
		-30,   0,  15,  20,  20,  15,   0, -30,
		-30,   5,  10,  15,  15,  10,   5, -30,
		-40, -20,   0,   5,   5,   0, -20, -40,
		-50, -40, -30, -30, -30, -30, -40, -50,
	},
	// Bishop
	{
		-20, -10, -10, -10, -10, -10, -10, -20,
		-10,   0,   0,   0,   0,   0,   0, -10,
		-10,   0,   5,  10,  10,   5,   0, -10,
		-10,   5,   5,  10,  10,   5,   5, -10,
		-10,   0,  10,  10,  10,  10,   0, -10,
		-10,  10,  10,  10,  10,  10,  10, -10,
		-10,   5,   0,   0,   0,   0,   5, -10,
		-20, -10, -10, -10, -10, -10, -10, -20,
	},
	// Rook
	{
		  0,   0,   0,   0,   0,   0,   0,   0,
		 10,  10,  10,  10,  10,  10,  10,  10,
		  0,   0,   0,   0,   0,   0,   0,   0,
		  0,   0,   0,   0,   0,   0,   0,   0,
		  0,   0,   0,   0,   0,   0,   0,   0,
		  0,   0,   0,   0,   0,   0,   0,   0,
		  0,   0,   0,   0,   0,   0,   0,   0,
		  0,   0,   0,   0,   0,   0,   0,   0,
	},
	// Queen
	{
		-20, -10, -10,  -5,  -5, -10, -10, -20,
		-10,   0,   0,   0,   0,   0,   0, -10,
		-10,   0,   5,   5,   5,   5,   0, -10,
		 -5,   0,   5,   5,   5,   5,   0,  -5,
		  0,   0,   5,   5,   5,   5,   0,  -5,
		-10,   5,   5,   5,   5,   5,   0, -10,
		-10,   0,   5,   0,   0,   0,   0, -10,
		-20, -10, -10,  -5,  -5, -10, -10, -20,
	},
	// King
	{
		-50, -40, -30, -20, -20, -30, -40, -50,
		-30, -20, -10,   0,   0, -10, -20, -30,
		-30, -10,  20,  30,  30,  20, -10, -30,
		-30, -10,  30,  40,  40,  30, -10, -30,
		-30, -10,  30,  40,  40,  30, -10, -30,
		-30, -10,  20,  30,  30,  20, -10, -30,
		-30, -30,   0,   0,   0,   0, -30, -30,
		-50, -30, -30, -30, -30, -30, -30, -50,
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
