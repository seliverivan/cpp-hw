#pragma once
#include "FallingBonus.h"
class BallSpeedDownBonus : public FallingBonus
{
public:
	BallSpeedDownBonus(const Vec2& center);
	void activate(Model& model) override;
};

