#pragma once

#include <cstdint>
#include <iostream>

#include "piece.hpp"

using Bitboard = uint64_t;

constexpr Bitboard EMPTY_BITBOARD = 0ULL;
constexpr Bitboard FULL_BITBOARD = ~EMPTY_BITBOARD;

inline bool IsSet(const Bitboard& b, int square) { return b & (1ULL << square); }
inline void Set  (Bitboard& b, int square) { b |=  (1ULL << square); }
inline void Clear(Bitboard& b, int square) { b &= ~(1ULL << square); }

struct PsqTables
{
	int mg[2][6][64];
	int eg[2][6][64];
};
extern const PsqTables Psq;
constexpr int PhaseWeight[6] = { 0, 1, 1, 2, 4, 0 };

struct BitboardBoard
{
    Bitboard pieceBitboards[2][6];
    Bitboard allPieces[2];
    Bitboard occupied;
	int psqMg[2]; // Material + PST of each color
	int psqEg[2];
	int phase; // 24 at the sore, 0 with only kings and pawns

	inline void Add(const Piece& p, int sq)
	{
		Bitboard mask = 1ULL << sq;
		int c = (p.GetColor() == Color::WHITE ? 0 : 1);
		int t = static_cast<int>(p.GetType()) - 1; // PAWN starts at 1

		pieceBitboards[c][t] |= mask;
		allPieces[c] |= mask;
		occupied |= mask;
		psqMg[c] += Psq.mg[c][t][sq];
		psqEg[c] += Psq.eg[c][t][sq];
		phase += PhaseWeight[t];

		//if (!pieceBitboards[0][5] || !pieceBitboards[1][5])
		//{
		//	std::cout << "Color: " << (c == 0 ? "White" : "Black") << " Piece type: " << t << " bitboard is now empty after removing from square " << sq << "\n";
		//	throw "empty bitboard";
		//}
	}

	inline void Remove(const Piece& p, int sq)
	{
		Bitboard mask = 1ULL << sq;
		int c = (p.GetColor() == Color::WHITE ? 0 : 1);
		int t = static_cast<int>(p.GetType()) - 1;

		pieceBitboards[c][t] &= ~mask;
		allPieces[c] &= ~mask;
		occupied &= ~mask;
		psqMg[c] -= Psq.mg[c][t][sq];
		psqEg[c] -= Psq.eg[c][t][sq];
		phase -= PhaseWeight[t];
	}
};