/*
 * HexGrid.cpp
 *
 * Author: Vitor, 2015-05-31
 */

#include "HexGrid.h"

#include <algorithm>
#include <cstdlib>

namespace {

struct Offset {
	int q;
	int r;
};

constexpr Offset DIRECTIONS[HexGrid::DIRECTION_COUNT] = {
	{ 1, 0 }, { 1, -1 }, { 0, -1 }, { -1, 0 }, { -1, 1 }, { 0, 1 }
};

} // namespace

HexGrid::HexGrid(int n, int m) : n(n), m(m), invalidHex(30, 30) {
	Populate();
}

void HexGrid::Populate() {
	int rowLength = n;
	int remainingRepeats = n - m;
	bool reachedLimit = false;
	for (int i = 0; i < n + m - 1; i++) {
		int offset = (i >= n) ? n - 1 : i;
		for (int j = 0; j < rowLength; j++) {
			hexagons.emplace_back(j - offset, i - ((n + m) / 2 - 1));
		}
		if (rowLength <= n + m - 1 && !reachedLimit) {
			rowLength++;
			if (rowLength == n + m - 1) {
				reachedLimit = true;
			}
		} else {
			if (remainingRepeats <= 0) {
				rowLength--;
			}
			remainingRepeats--;
		}
	}
}

bool HexGrid::IsValid(int q, int r) const {
	if (q > n - 1 || q < -(n - 1)) {
		return false;
	}
	return r >= std::max(-m - q, -m) && r <= std::min(m - q, m);
}

int HexGrid::RowOffset(int r) const {
	int offset = 0;
	for (int row = r; row > -m; row--) {
		offset += std::abs(std::abs(m) - std::abs(row));
	}
	return offset;
}

Hex& HexGrid::At(int q, int r) {
	if (IsValid(q, r)) {
		return hexagons[n * (m + r) + RowOffset(r) + std::max(r, 0) + q];
	}
	// Off the board: a member, reset to "blocked, nothing on it" in case a
	// caller changed it. (Returning a local here used to corrupt memory.)
	invalidHex.isEmpty = false;
	invalidHex.isTower = false;
	invalidHex.unit = nullptr;
	invalidHex.tower = nullptr;
	return invalidHex;
}

Hex& HexGrid::At(int index) {
	return hexagons[index];
}

Hex& HexGrid::GetNeighbor(const Hex& hex, int direction) {
	const Offset& offset = DIRECTIONS[direction];
	return At(hex.GetQ() + offset.q, hex.GetR() + offset.r);
}

int HexGrid::Size() const {
	return static_cast<int>(hexagons.size());
}

void HexGrid::Render() {
	for (Hex& hex : hexagons) {
		hex.Render();
	}
}

void HexGrid::UnhighlightAll() {
	for (Hex& hex : hexagons) {
		hex.Unhighlight();
	}
}
