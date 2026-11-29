// The window doesn't exist in the Linux build: GraphicsEngine does nothing (UCI only)
#include "graphics/graphicsEngine.hpp"

GraphicsEngine::GraphicsEngine() {}
GraphicsEngine::~GraphicsEngine() {}
void GraphicsEngine::Render(const Square[64]) {}
void GraphicsEngine::RenderBoard(const Square[64]) {}
void GraphicsEngine::RenderPieces(const Square[64]) {}
void GraphicsEngine::RenderBitboard(uint64_t) {}
int GraphicsEngine::GetInputs() { return -1; }
void GraphicsEngine::DrawSquareHighlight(int, SDL_Color) {}
void GraphicsEngine::Initialize() {}
void GraphicsEngine::Shutdown() {}
