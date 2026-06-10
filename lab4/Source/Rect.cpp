#include "Rect.h"

Rect::Rect(double x0, double y0, double w0, double h0)
    : x(x0), y(y0), width(w0), height(h0) {}

bool Rect::contains(const Vec2& point) const {
    return point.getX() >= x && point.getX() <= x + width && point.getY() >= y && point.getY() <= y + height;
}

bool Rect::intersects(const Rect& other) const {
    return !(x + width < other.x || other.x + other.width < x || y + height < other.y || other.y + other.height < y);
}

double Rect::getX() const {
    return x;
}

double Rect::getY() const {
    return y;
}

double Rect::getWidth() const {
    return width;
}

double Rect::getHeight() const {
    return height;
}

void Rect::setX(double x) {
    this->x = x;
}

void Rect::setY(double y) {
    this->y = y;
}

void Rect::setWidth(double w) {
    this->width = w;
}

void Rect::setHeight(double h) {
    this->height = h;
}
