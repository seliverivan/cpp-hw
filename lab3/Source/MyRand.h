#pragma once
#include <random>

namespace MyRand {
	static std::random_device rnd;
	static std::mt19937 gener(rnd());
}