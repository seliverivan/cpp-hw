#include "UnbreakableBlock.h"

UnbreakableBlock::UnbreakableBlock(double x, double y, double w, double h) : Block(x, y, w, h, BonusType::NoBonus) {}

void UnbreakableBlock::getColor(float& r, float& g, float& b) const {
    r = 0.5f; g = 0.5f; b = 0.5f;
}

bool UnbreakableBlock::onHit(Ball& ball) {
    return false;
}

bool UnbreakableBlock::isDestructible() const{
    return false;
}