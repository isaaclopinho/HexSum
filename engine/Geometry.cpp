/*
 * Geometry.cpp
 *
 * Author: Isaac
 */

#include "Geometry.h"

#include <cmath>

Point::Point(float x, float y) : x(x), y(y) {
}

Point Point::operator+(const Point& rhs) const {
	return Point(x + rhs.x, y + rhs.y);
}

Point Point::operator-(const Point& rhs) const {
	return Point(x - rhs.x, y - rhs.y);
}

float Point::Distance(const Point& a, const Point& b) {
	return std::hypot(a.x - b.x, a.y - b.y);
}

Rect::Rect(float x, float y, float w, float h) : x(x), y(y), w(w), h(h) {
}

Point Rect::Center() const {
	return Point(x + w / 2, y + h / 2);
}

bool Rect::Contains(float px, float py) const {
	return px >= x && px <= x + w && py >= y && py <= y + h;
}

bool Rect::Intersects(const Rect& other) const {
	return x < other.x + other.w && other.x < x + w && y < other.y + other.h && other.y < y + h;
}

float Rect::Distance(const Rect& a, const Rect& b) {
	return Point::Distance(a.Center(), b.Center());
}
