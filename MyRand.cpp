#pragma once
#include "MyRand.h"

namespace MyRand {
	std::random_device rnd;
	std::mt19937 gener(rnd());
}
