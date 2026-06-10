#pragma once
#include "Vec2.h"
#include "Constants.h"

class Ball {
private:
    Vec2 pos;
    Vec2 vel;
    double radius;
    bool sticky;
    bool active;
public:

    Ball();
    Ball(const Vec2& p, const Vec2& v, const double r, const bool s, const bool a);
    void launch(const Vec2& vel0);
    void update(double dt);
    void stickTo(const Vec2& platformCenter, double platformY);
    Vec2 getPos() const;
    Vec2 getVel() const;
    double getRadius() const;
    bool isSticky() const;
    bool isActive() const;
    void setPos(const Vec2& p);
    void setVel(const Vec2& v);
    void setRadius(const double r);
    void setSticky(bool s);
    void setActive(bool a);
    ~Ball() = default;
};