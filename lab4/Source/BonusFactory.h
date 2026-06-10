#pragma once
#include <memory>
#include "FallingBonus.h"
#include "BonusType.h"

class BonusFactory {
public:
    static std::unique_ptr<FallingBonus> createBonus(BonusType type, const Vec2& center);
};