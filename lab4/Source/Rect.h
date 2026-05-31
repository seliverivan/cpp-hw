#pragma once
#include "Vec2.h"

class Rect
{
private:
    double x;
    double y;
    double width;
    double height;
public:
    Rect(double x0 = 0, double y0 = 0, double w0 = 0, double h0 = 0);
    bool contains(const Vec2& point) const;
    bool intersects(const Rect& other) const;
    double getX() const;
    double getY() const;
    double getWidth() const;
    double getHeight() const;
    void setX(double x);
    void setY(double y);
    void setWidth(double w);
    void setHeight(double h);
    ~Rect() = default;
};

