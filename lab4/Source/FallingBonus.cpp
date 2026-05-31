#include "FallingBonus.h"

FallingBonus::FallingBonus(const Vec2& center, BonusType t, double size, double speed) {
    rect = Rect(center.getX() - size / 2, center.getY() - size / 2, size, size);
    type = t;
    fallSpeed = speed;
    active = true;
}

void FallingBonus::update(double dt) {
    if (active) rect.setY(rect.getY() + fallSpeed * dt);
}

const Rect& FallingBonus::getRect() const {
    return rect;
}

BonusType FallingBonus::getType() const {
    return type;
}

bool FallingBonus::isActive() const {
    return active;
}

void FallingBonus::deactivate() {
    active = false;
}