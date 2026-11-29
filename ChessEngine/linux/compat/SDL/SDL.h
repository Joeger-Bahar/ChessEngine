#pragma once
// Linux stand-in for SDL: the UCI engine never opens a window, so these are only the types the headers name
#include <cstdint>
struct SDL_Color { uint8_t r, g, b, a; };
struct SDL_Texture;
struct SDL_Window;
struct SDL_Renderer;
