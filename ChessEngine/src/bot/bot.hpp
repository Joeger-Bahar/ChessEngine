#pragma once

#include <chrono>
#include <vector>
#include <atomic>
#include <functional>

#include "opening.hpp"

#include "core/piece.hpp"
#include "core/boardCalculator.hpp"
#include "core/engine.hpp"
#include "core/TT.hpp"
#include "core/eval.hpp"
#include "graphics/graphicsEngine.hpp"

#define MAX_PLY 128
#define MAX_MOVES 256 // Max amount of legal moves is 218
#define NUM_PIECES 6
#define CORRECTION_BITS 14 // A correction table has 2^14 entries for each side to move
#define CORRECTION_GRAIN 256 // Correction entries are 1/256 centipawns
#define CORRECTION_LIMIT (64 * CORRECTION_GRAIN) // One entry corrects at most 64 centipawns

struct SearchStackEntry
{
	Move move = 0;
	Move excludedMove = 0; // Move to skip during singular extension
	int pieceIndex = -1; // color*6 + (type-1), -1 for null move
	int staticEval = 0;
	bool inCheck = false;
	bool nullMove = false;
	int doubleExtensions = 0; // Double extensions on the path to this node
	int moveCount = 0; // Legal moves made so far in this node
	Pieces captured = Pieces::NONE;
	int statScore = 0; // History score of the quiet move made from this node
	bool ttPv = false; // This position is or was on the PV
	int cutoffCount = 0; // Beta cutoffs at this ply since the node two plies up started
	Bitboard threats = 0; // Squares the opponent attacks in this position
};

enum class Stage : uint8_t
{
	TT_MOVE, GEN_CAPTURES, GOOD_CAPTURES, KILLER1, KILLER2, COUNTER,
	GEN_QUIETS, QUIETS, BAD_CAPTURES, DONE
};

struct MovePicker
{
	Stage stage = Stage::TT_MOVE;
	int ply = 0;
	Move ttMove = Move();
	Move killer1 = Move();
	Move killer2 = Move();
	Move counter = Move();
	size_t captureIndex = 0; // Next move in moveLists[ply]
	size_t quietIndex = 0; // Next move in quietLists[ply]
	bool skipQuiets = false; // Set by LMP. No more quiet moves
	bool inCheck = false; // Only keep moves that can get out of check
	int kingSq = -1;
	Bitboard evasionSquares = 0;
};

class Bot
{
public:
	Bot(Engine* engine, Color color);
	Move GetMove();
	Move GetMoveUCI(int timeForMove, int softTime = -1);
	void SetColor(Color color);
	const Color GetColor() const { return botColor; }

	void Clear();
	inline void SetHashSize(int megabytes) { tt.Resize(megabytes); }
	void InitLMRTable(); // Fills lmrTable from LMRBase and LMRDivisor
	inline void SetThreadCount(int threads) { this->threads = threads; }

	// Lazy SMP. Helper threads run this same search on their own board, sharing the TT.
	void SetEngine(Engine* newEngine) { engine = newEngine; }
	void MakeHelper(int index) { isHelper = true; helperIndex = index; }
	void HelperSearch(); // Searches until the main thread calls StopHelpers()
	// Called by the main thread once it needs to actually search to start helpers
	void SetSearchStartCallback(std::function<void()> callback) { onSearchStart = std::move(callback); }
	static void ResetHelperState(); // Before helpers start: clears the stop flag and node count
	static void StopHelpers();      // Tells the helper threads to finish

private:
	bool SEE(Move move, int threshold);

	int Search(int depth, int ply, int alpha, int beta, bool cutNode);
	int Qsearch(int alpha, int beta, int ply, int qply = 0);
	void ScoreMoves(const std::vector<Move>& moves, int* scores, int ply, bool onlyMVVLVA, Move ttMove = Move());
	void OrderMoves(std::vector<Move>& moves, int ply, bool onlyMVVLVA, Move firstMove = Move());
	// Next move of the staged move gen
	Move NextMove(MovePicker& mp);
	bool IsRefutation(Move move, const MovePicker& mp);

	// UCI output
	void PrintInfo(int depth, int score, Move rootMove);
	std::string GetPV(Move rootMove, int maxLength);

	TranspositionTable& tt = SharedTT(); // Singleton table
	// [color][pieces][start square][end square]
	int historyHeuristic[2][NUM_PIECES][64][64][2][2] = {};
	// The quiet history of a move. Moves from or to squares the opponent attacks have their own entires
	int& QuietHistory(int pieceIndex, Move move, Bitboard threats)
	{
		int from = GetStart(move);
		int to = GetEnd(move);
		return historyHeuristic[pieceIndex / 6][pieceIndex % 6][from][to][(threats >> from) & 1][(threats >> to) & 1];
	}
	Bitboard Threats(); // Squares the opponent attacks
	bool UpcomingRepetition(int ply); // The STM can repeat a position from earlier
	Engine* engine;
	Color botColor;
	
	// Continuation history
	std::vector<int16_t> contHistory;
	std::vector<Move> moveLists[MAX_PLY]; // Has capture/noisy moves
	std::vector<Move> qMoveLists[MAX_PLY];
	int moveScores[MAX_PLY][MAX_MOVES];  // Scores for moveLists[ply]
	int qMoveScores[MAX_PLY][MAX_MOVES]; // Scores for qMoveLists[ply
	std::vector<Move> probCutLists[MAX_PLY];
	std::vector<Move> quietLists[MAX_PLY]; // Quiet moves for the search
	int quietMoveScores[MAX_PLY][MAX_MOVES]; // Scores

	SearchStackEntry searchStack[MAX_PLY + 8];
	Move previousMoves[MAX_PLY] = {};
	Move killerMoves[MAX_PLY][2];
	Move counterMoves[2][64][64];
	int lmrTable[64][64];

	// Capture history [moving piece][to square][captured piece type]
	int captureHistory[12][64][6] = {};
	int& CaptureHistoryEntry(Move move);

	int16_t pawnCorrection[2][1 << CORRECTION_BITS] = {};
	int16_t pieceCorrection[2][2][1 << CORRECTION_BITS] = {};
	std::vector<int16_t> contCorrection;

	int CorrectionEntries(const SearchStackEntry* ss, int16_t* entries[]); // This position's entries
	int CorrectedEval(int rawEval, const SearchStackEntry* ss);
	void UpdateCorrection(const SearchStackEntry* ss, int depth, int error);

	// Stockfish 11 feature. Updates the continuation histories of the move made at node ss
	void UpdateContinuation(SearchStackEntry* ss, int piece, int to, int bonus);

	// Start time of the search, used for time control
	std::chrono::time_point<std::chrono::steady_clock> startTime;
	int nodesSearched;
	int rootDepth = 0;
	int timePerTurn = 12000; // In milliseconds
	int softTime = -1;
	int nmpMinPly = 0; // No null moves before this play, while a null move result is being verified
	int lastSearchScore; // Our score after the last search for time management
	int threads = 1;
	bool quitEarly = false;

	// Lazy SMP
	bool isHelper = false;
	int helperIndex = 0;
	std::function<void()> onSearchStart;
};
