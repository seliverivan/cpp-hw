#include "SpeedUpBlock.h"
#include "Constants.h"

SpeedUpBlock::SpeedUpBlock(double x, double y, double w, double h, BonusType bonus) : Block(x, y, w, h, bonus) {}

void SpeedUpBlock::getColor(float& r, float& g, float& b) const {
    r = 1.0f; g = 0.5f; b = 0.0f; 
}

bool SpeedUpBlock::onHit(Ball& ball) {
    Vec2 vel = ball.getVel();
    vel = vel * SPEED_UP_FACTOR;
    double maxSpeed = MAX_SPEED_AFTER_BOOST;
    if (vel.length() > maxSpeed) {
        vel = vel * (maxSpeed / vel.length());
    }
    ball.setVel(vel);
    destroyed = true;
    return true;
}