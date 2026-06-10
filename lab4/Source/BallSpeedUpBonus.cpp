#include "BallSpeedUpBonus.h"
#include "Model.h"
#include "Constants.h"

BallSpeedUpBonus::BallSpeedUpBonus(const Vec2& center)
    : FallingBonus(center, BonusType::BallSpeedUp) {}

void BallSpeedUpBonus::activate(Model& model) {
    Ball& ball = model.getBall();
    Vec2 v = ball.getVel();
    v = v * BALL_SPEED_UP_FACTOR;
    if (v.length() > MAX_BALL_SPEED)
        v = v * (MAX_BALL_SPEED / v.length());
    ball.setVel(v);
}