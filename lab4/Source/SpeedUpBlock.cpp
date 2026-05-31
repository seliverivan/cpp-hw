#include "SpeedUpBlock.h"

SpeedUpBlock::SpeedUpBlock(double x, double y, double w, double h, BonusType bonus) : Block(x, y, w, h, bonus) {}

void SpeedUpBlock::getColor(float& r, float& g, float& b) const {
    r = 1.0f; g = 0.5f; b = 0.0f; 
}

bool SpeedUpBlock::onHit(Ball& ball) {
    Vec2 vel = ball.getVel();
    vel = vel * 1.2;
    double maxSpeed = 1000.0;
    if (vel.length() > maxSpeed) {
        vel = vel * (maxSpeed / vel.length());
    }
    ball.setVel(vel);
    destroyed = true;
    return true;
}