#pragma once
#include "FallingBonus.h"
class PlatformSizeDownBonus : public FallingBonus
{
public:
	PlatformSizeDownBonus(const Vec2& center);
	void activate(Model& model) override;
};

