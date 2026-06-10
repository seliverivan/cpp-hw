// Platform.cpp
#include "Platform.h"
#include "Constants.h"

Platform::Platform(double x, double y, double width, double height, double spd) {
    rect = Rect(x, y, width, height);
    speed = spd;
    minWidth = PLATFORM_MIN_WIDTH;
    maxWidth = PLATFORM_MAX_WIDTH;
}

void Platform::moveLeft(double dt) {
    rect.setX(rect.getX() - speed * dt);
    clamp();
}

void Platform::moveRight(double dt) {
    rect.setX(rect.getX() + speed * dt);
    clamp();
}

void Platform::resize(double newWidth) {
    double centerX = rect.getX() + rect.getWidth() / 2.0;
    double clamped = newWidth;
    if (clamped < PLATFORM_MIN_WIDTH) {
        clamped = PLATFORM_MIN_WIDTH;
    }
    if (clamped > PLATFORM_MAX_WIDTH) {
        clamped = PLATFORM_MAX_WIDTH;
    }
    rect.setWidth(clamped);
    rect.setX(centerX - clamped / 2.0);
    clamp();
}

void Platform::clamp(double leftBound, double rightBound) {
    double x = rect.getX();
    double w = rect.getWidth();
    if (x < leftBound) {
        rect.setX(leftBound);
    }
    if (x + w > rightBound) {
        rect.setX(rightBound - w);
    }
}

const Rect& Platform::getRect() const { 
    return rect; 
}

double Platform::getSpeed() const { 
    return speed; 
}

void Platform::setSpeed(double spd) { 
    speed = spd;
}