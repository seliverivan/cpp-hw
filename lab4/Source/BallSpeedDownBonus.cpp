#include "BallSpeedDownBonus.h"
#include "Model.h"
#include "Constants.h"

BallSpeedDownBonus::BallSpeedDownBonus(const Vec2& center)
    : FallingBonus(center, BonusType::BallSpeedDown) {}

void BallSpeedDownBonus::activate(Model& model) {
    Ball& ball = model.getBall();
    Vec2 v = ball.getVel();
    v = v * BALL_SPEED_DOWN_FACTOR;
    double minSpd = MIN_BALL_SPEED;
    if (v.length() < minSpd && v.length() > 0) {
        v = v * (minSpd / v.length());
    }
    ball.setVel(v);
}