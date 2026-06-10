#pragma once
#include "FallingBonus.h"
#include "Vec2.h"

class StickyBonus : public FallingBonus
{
public:
    StickyBonus(const Vec2& center);
    void activate(Model& model) override;
};

