#include "Block.h"

Block::Block(double x, double y, double w, double h, BonusType bonus) {
    rect = Rect(x, y, w, h);
    destroyed = false;
    bonusType = bonus;
}

bool Block::isDestroyed() const {
    return destroyed; 
}
const Rect& Block::getRect() const { 
    return rect; 
}

bool Block::hasBonus() const { 
    return false; 
}

bool Block::isDestructible() const { return true; }

Vec2 Block::getCenter() const { 
    return Vec2(rect.getX() + rect.getWidth() / 2, rect.getY() + rect.getHeight() / 2); 
}

BonusType Block::getBonusType() const {
    return bonusType;
}

