#pragma once
#include "FallingBonus.h"
class RandomTrajectoryBonus :  public FallingBonus
{
public:
	RandomTrajectoryBonus(const Vec2& center);
	void activate(Model& model) override;
};

