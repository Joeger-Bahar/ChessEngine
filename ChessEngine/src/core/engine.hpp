#pragma once

#include <unordered_map>
#include <vector>
#include <string>

#include "piece.hpp"
#include "square.hpp"
#include "move.hpp"
#include "boardCalculator.hpp"
#include "gameState.hpp"
#include "zobrist.hpp"

#include "graphics/graphicsEngine.hpp"
#include "bitboard.hpp"

class Bot;

class Engine
{
public:
	Engine();
	Engine(std::string fen);
	~Engine();
	void Init(std::string fen);
	void Reset();
	void LoadPosition(std::string fen);

	void Update();
	void Render();

	void MakeMove(const Move move);
	void UndoMove();
	void MakeNullMove();
	void UndoNullMove();
	void UndoTurn();

	void SetBot(Bot* bot);
	void CheckKingInCheck(); // Sets checkStatus
	void CheckCheckmate();

	const Square(&GetBoard() const)[64]{ return board; }
	const BitboardBoard& GetBitboardBoard() const { return bitboards; }
	const Color GetCurrentPlayer() const { return GameState::currentPlayer; }
	const uint64_t GetZobristKey() { return zobristKey; }
	const std::vector<uint64_t>& GetPositionStack() const { return positionStack; }
	std::string GetFEN() const; // Get current position in FEN notation
	uint64_t ComputeFullHash() const;

	bool IsDraw() const;
	bool IsThreefold() const;
	bool HasRepeated() const;
	bool IsRepetitionDraw(int ply) const; // For the search: see engine.cpp
	bool EnPassantCapturable(Color capturer) const; // See engine.cpp
	bool Is50Move() const;
	bool IsInsufficientMaterial() const;
	bool GivesCheck(Move move) const;
	inline const bool IsOver() const { return GameState::checkmate || GameState::draw; }
	inline const bool InCheck(Color color) { return (GameState::checkStatus & (IsWhite(color) ? 0b10 : 0b01)) != 0; }
	inline const bool IsCheckmate(Color color) { return GameState::checkmate && InCheck(color); }
	inline const int GetKingPosition(Color color) const { return IsWhite(color) ? whiteKingPos : blackKingPos; }

	int PieceToIndex(const Piece& p) const;
	bool ValidMove(const Piece piece, const Move move); // Checks if the move is valid for the piece

private:
	bool StoreMove(Move& move);   // Returns if there was a second click to make a move
	void ProcessMove(Move& move); // Validates move

	void UpdateEndgameStatus();
	void UpdateCastlingRights(const Move move, const Piece movingPiece, const Piece targetPiece);
	void UpdateEnPassantSquare(const Move move);
	void AppendUndoList(BoardState state, const Move move);

	inline void ChangePlayers() { GameState::currentPlayer = Opponent(GameState::currentPlayer); }

	// Castling rights as 4 bits, in the order of Zobrist::castlingRights
	static int CastlingMask()
	{
		return GameState::whiteCastlingRights[1]
			| (GameState::whiteCastlingRights[0] << 1)
			| (GameState::blackCastlingRights[1] << 2)
			| (GameState::blackCastlingRights[0] << 3);
	}

	GraphicsEngine graphics;
	Square board[64];

	BitboardBoard bitboards;

	Zobrist zobrist;
	uint64_t zobristKey = 0;

	std::vector<uint64_t> positionStack; // To know what to decrement on undo

	std::vector<Move> moveHistory;
	std::vector<BoardState> undoHistory;

	int firstClick;			  // Not static variable for rendering purposes
	int whiteKingPos = -1;
	int blackKingPos = -1;

	Bot* bots[2] = { nullptr, nullptr };
	bool botPlaying[2] = { false, false };
};