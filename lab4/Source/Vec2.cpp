#include "Vec2.h"
#include <cmath>
Vec2::Vec2(double x0, double y0) {
	x = x0;
	y = y0;
}

Vec2 Vec2::operator+(const Vec2& other) const { 
	return Vec2(x + other.x, y + other.y); 
}
Vec2 Vec2::operator-(const Vec2& other) const { 
	return Vec2(x - other.x, y - other.y); 
}
Vec2 Vec2::operator*(double mult) const {
	return Vec2(x * mult, y * mult); 
}

Vec2& Vec2::operator+=(const Vec2& other) { 
	x += other.x; 
	y += other.y; 
	return *this; 
}

double Vec2::length() const { 
	return std::sqrt(x * x + y * y);
}

double Vec2::getX() const { 
	return x; 
}

double Vec2::getY() const {
	return y; 
}

void Vec2::setX(double x) { 
	this->x = x;
}

void Vec2::setY(double y) { 
	this->y = y;
}

void Vec2::normalize() { 
	double len = length();
	if (len > 0) { 
		x /= len;
		y /= len;
	} 
}

Vec2 Vec2::normalized() const { 
	double len = length(); 
	if (len > 0) {
		return Vec2(x / len, y / len);
	}
	return *this;
}