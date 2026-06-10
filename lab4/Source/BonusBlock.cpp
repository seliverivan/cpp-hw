#include "BonusBlock.h"

BonusBlock::BonusBlock(double x, double y, double w, double h, BonusType bonus)
    : Block(x, y, w, h, bonus) {}

void BonusBlock::getColor(float& r, float& g, float& b) const {
    r = 1.0f; g = 0.8f; b = 0.0f; 
}

bool BonusBlock::onHit(Ball& ball) {
    destroyed = true;
    return true;
}
bool BonusBlock::hasBonus() const {
    if (bonusType == BonusType::NoBonus || bonusType == BonusType::BonusCount) {
        return false;
    }
    return true;
}
