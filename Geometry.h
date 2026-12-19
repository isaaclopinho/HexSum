/*
 * Geometry.h
 *
 * Basic 2D geometry: axis-aligned rectangles and points.
 */

#ifndef GEOMETRY_H_
#define GEOMETRY_H_

class Point;

class Rect {
public:
	float x;
	float y;
	float w;
	float h;

	Rect();
	Rect(float, float, float, float);

	void SetX(float);
	void SetY(float);
	void SetWidth(float);
	void SetHeight(float);

	float GetX();
	float GetY();
	float GetWidth();
	float GetHeight();

	Rect* SumRect(Point, Rect);
	Point CenterRect() const;
	float Distance(Rect, Rect);
	bool IsInside(float, float);
};

class Point {
public:
	float x;
	float y;

	Point();
	Point(float, float);

	void setX(float);
	void setY(float);

	float getX();
	float getY();

	float Distance(Point, Point);
	Point* SumPoint(Point, Point);
	float InclinacaoReta(Point, Point);
	Point operator+(const Point& rhs) const;
	Point operator-(const Point& rhs) const;
};

#endif /* GEOMETRY_H_ */
