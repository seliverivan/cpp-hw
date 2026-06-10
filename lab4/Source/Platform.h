#pragma once
#include "Rect.h"

class Platform {
private:
    Rect rect;
    double speed; //pixels per sec
    double minWidth;
    double maxWidth;
public:
    Platform(double x, double y, double width, double height, double spd = 500.0);
    void moveLeft(double dt);
    void moveRight(double dt);
    void resize(double newWidth);
    void clamp(double leftBound = 0, double rightBound = 800);
    const Rect& getRect() const;
    double getSpeed() const;
    void setSpeed(double spd);
    ~Platform() = default;
};