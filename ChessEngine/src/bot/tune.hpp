#pragma once
#include <vector>

// Struct for a search constant than can be changed over UCI
// so the SPSA tuner can try other values without recompiling
struct TunableParam
{
	const char* name;
	int* value;
	int min, max;
};

// Every tunable constant in the order they are defined
inline std::vector<TunableParam>& TunableParams()
{
	static std::vector<TunableParam> params;
	return params;
}

// TUNABLE(Name, default, min, max) defines int Name = default and registers it as a UCI option
#define TUNABLE(name, value, lo, hi) \
	int name = value; \
	static const bool name##Registered = (TunableParams().push_back({ #name, &name, lo, hi}), true)