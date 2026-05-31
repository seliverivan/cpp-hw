#include "HealthBlock.h"
HealthBlock::HealthBlock(double x, double y, double w, double h, int hp, BonusType bonus) : Block(x, y, w, h, bonus), health(hp) {}

void HealthBlock::getColor(float& r, float& g, float& b) const {
    r = 0.2f; g = 0.6f; b = 1.0f;
}
bool HealthBlock::onHit(Ball& ball) {
    health--;
    if (health <= 0) {
        destroyed = true;
        return true;
    }
    return false;
}
bool HealthBlock::hasBonus() const {
    return true;
}