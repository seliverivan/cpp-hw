#pragma once
#include "FallingBonus.h"
class PlatformSizeUpBonus : public FallingBonus
{
public:
    PlatformSizeUpBonus(const Vec2& center);
    void activate(Model& model) override;
};

