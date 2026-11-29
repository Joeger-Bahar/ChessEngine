#!/usr/bin/env bash
# Builds the engine on Linux, UCI only (no window).
#   bash build.sh              -> linux/chessengine
#   bash build.sh <output>     -> somewhere else, e.g. bash build.sh ~/spsa/spsa_engine
# Needs g++ (or clang++ with CXX=clang++) and gcc. Nothing in src/ changes: compat/ stands in for the
# Windows-only headers (Windows.h, intrin.h, SDL) and for two includes whose letter case differs from the files.
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
PROJECT="$(dirname "$HERE")"
SRC="$PROJECT/src"
OUT="${1:-$HERE/chessengine}"
CXX="${CXX:-g++}"
CC="${CC:-gcc}"
FLAGS="-O3 -march=native -DNDEBUG"   # -march=native: use everything this CPU has (BMI2 for PEXT, popcnt, ...)

BUILD="$(mktemp -d)"
trap 'rm -rf "$BUILD"' EXIT

# Fathom (tablebase probing) is C
"$CC" $FLAGS -std=gnu11 -w -I"$PROJECT/include/Fathom/src" -c "$PROJECT/include/Fathom/src/tbprobe.c" -o "$BUILD/tbprobe.o"

"$CXX" -std=c++20 $FLAGS -flto=auto -w \
	-I"$HERE/compat" -I"$SRC" -I"$SRC/core" -I"$PROJECT/include" -I"$PROJECT/include/Fathom/src" \
	-include "$HERE/compat/msvc.h" \
	"$SRC"/core/*.cpp "$SRC"/bot/*.cpp "$SRC"/uci/*.cpp "$SRC/main.cpp" \
	"$HERE/graphics_stub.cpp" "$BUILD/tbprobe.o" \
	-o "$OUT" -lpthread
echo "Built $OUT"
