/*
 * Collision.h
 *
 * Separating-axis collision test between two rotated rectangles.
 *
 * Author: Isaac
 */

#ifndef COLLISION_H_
#define COLLISION_H_

#include <algorithm>
#include <cmath>

#include "Geometry.h"

class Collision {
public:
	static bool IsColliding(const Rect& a, const Rect& b, float angleOfA, float angleOfB) {
		Point A[] = { Point(a.x, a.y + a.h), Point(a.x + a.w, a.y + a.h),
		              Point(a.x + a.w, a.y), Point(a.x, a.y) };
		Point B[] = { Point(b.x, b.y + b.h), Point(b.x + b.w, b.y + b.h),
		              Point(b.x + b.w, b.y), Point(b.x, b.y) };

		for (Point& v : A) {
			v = Rotate(v - a.Center(), angleOfA) + a.Center();
		}
		for (Point& v : B) {
			v = Rotate(v - b.Center(), angleOfB) + b.Center();
		}

		Point axes[] = { Norm(A[0] - A[1]), Norm(A[1] - A[2]), Norm(B[0] - B[1]), Norm(B[1] - B[2]) };

		for (const Point& axis : axes) {
			float projections[4];

			for (int i = 0; i < 4; ++i) projections[i] = Dot(A[i], axis);
			float minA = *std::min_element(projections, projections + 4);
			float maxA = *std::max_element(projections, projections + 4);

			for (int i = 0; i < 4; ++i) projections[i] = Dot(B[i], axis);
			float minB = *std::min_element(projections, projections + 4);
			float maxB = *std::max_element(projections, projections + 4);

			if (maxA < minB || minA > maxB) {
				return false;
			}
		}
		return true;
	}

private:
	static float Magnitude(const Point& p) {
		return std::sqrt(p.x * p.x + p.y * p.y);
	}

	static Point Norm(const Point& p) {
		float magnitude = Magnitude(p);
		return Point(p.x / magnitude, p.y / magnitude);
	}

	static float Dot(const Point& a, const Point& b) {
		return a.x * b.x + a.y * b.y;
	}

	static Point Rotate(const Point& p, float angle) {
		float cs = std::cos(angle);
		float sn = std::sin(angle);
		return Point(p.x * cs - p.y * sn, p.x * sn + p.y * cs);
	}
};

#endif /* COLLISION_H_ */
