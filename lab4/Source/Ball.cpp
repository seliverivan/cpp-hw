#include "Ball.h"
#include "Constants.h"

Ball::Ball() {
    pos = Vec2(0, 0);
    vel = Vec2(0, 0);
    radius = BALL_DEFAULT_RADIUS;
    sticky = true;
    active = true;
}

Ball::Ball(const Vec2& p, const Vec2& v, double r, bool s, bool a) {
    pos = p;
    vel = v;
    radius = r;
    sticky = s;
    active = a;
}

void Ball::launch(const Vec2& vel0) { 
    vel = vel0; 
    sticky = false; 
}

void Ball::update(double dt) {
    if (!sticky && active) {
        pos = pos + vel * dt;
    }
}

void Ball::stickTo(const Vec2& platformCenter, double platformY) {
    pos.setX(platformCenter.getX());
    pos.setY(platformY - radius);
}

Vec2 Ball::getPos() const { 
    return pos; 
}
Vec2 Ball::getVel() const { 
    return vel; 
}

double Ball::getRadius() const { 
    return radius; 
}

bool Ball::isSticky() const {
    return sticky;
}
bool Ball::isActive() const {
    return active;
}

void Ball::setPos(const Vec2& p) { 
    pos = p; 
}

void Ball::setVel(const Vec2& v) { 
    vel = v; 
}

void Ball::setRadius(double r) { 
    radius = r; 
}

void Ball::setSticky(bool s) {
    sticky = s;
}

void Ball::setActive(bool a) {
    active = a;
}