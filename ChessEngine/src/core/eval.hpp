#pragma once

#include "engine.hpp"
#include "movegen.hpp"

#include <algorithm>
#include <bit>
#include <cstdlib>


int Eval(Color player, const Engine* engine);

Bitboard BetweenBB(int a, int b);