/*
 * Geometry.h
 *
 * Basic 2D geometry value types.
 *
 * Author: Isaac
 */

#ifndef GEOMETRY_H_
#define GEOMETRY_H_

struct Point {
	float x = 0;
	float y = 0;

	Point() = default;
	Point(float x, float y);

	Point operator+(const Point& rhs) const;
	Point operator-(const Point& rhs) const;

	static float Distance(const Point& a, const Point& b);
};

struct Rect {
	float x = 0;
	float y = 0;
	float w = 0;
	float h = 0;

	Rect() = default;
	Rect(float x, float y, float w, float h);

	Point Center() const;
	bool Contains(float px, float py) const;
	// Axis-aligned overlap test.
	bool Intersects(const Rect& other) const;

	static float Distance(const Rect& a, const Rect& b);
};

#endif /* GEOMETRY_H_ */
