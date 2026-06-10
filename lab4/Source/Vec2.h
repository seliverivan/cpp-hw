#pragma once
class Vec2
{
private:
	double x;
	double y;
public:
    Vec2(double x0 = 0, double y0 = 0);
    Vec2 operator+(const Vec2& other) const;
    Vec2 operator-(const Vec2& other) const;
    Vec2 operator*(double mult) const;
    Vec2& operator+=(const Vec2& other);
    double length() const;
    double getX() const;
    double getY() const;
    void setX(double x);
    void setY(double y);
    void normalize();
    Vec2 normalized() const;
    ~Vec2() = default;
};

