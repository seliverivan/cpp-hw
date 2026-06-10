#pragma once
#include "FallingBonus.h"
class OneTimeFloorBonus : public FallingBonus
{
public:
	OneTimeFloorBonus(const Vec2& center);
	void activate(Model& model) override;
};

