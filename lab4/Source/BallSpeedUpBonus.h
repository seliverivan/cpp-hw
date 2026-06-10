#pragma once
#include "FallingBonus.h"
class BallSpeedUpBonus : public FallingBonus
{
public:
	BallSpeedUpBonus(const Vec2& center);
	void activate(Model& model) override;
};

