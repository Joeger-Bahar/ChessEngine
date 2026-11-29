#pragma once
// Linux stand-ins for the MSVC intrinsics the engine uses, built on GCC/Clang builtins
#include <cstdint>
#include <immintrin.h>   // _pext_u64 and _mm_prefetch come from here on Linux

inline unsigned char _BitScanForward64(unsigned long* index, unsigned long long mask)
{
	if (!mask) return 0;
	*index = __builtin_ctzll(mask);
	return 1;
}
inline unsigned char _BitScanReverse64(unsigned long* index, unsigned long long mask)
{
	if (!mask) return 0;
	*index = 63 - __builtin_clzll(mask);
	return 1;
}
inline unsigned long long __popcnt64(unsigned long long v) { return __builtin_popcountll(v); }
inline unsigned int __popcnt(unsigned int v) { return __builtin_popcount(v); }
inline unsigned long long _byteswap_uint64(unsigned long long v) { return __builtin_bswap64(v); }
