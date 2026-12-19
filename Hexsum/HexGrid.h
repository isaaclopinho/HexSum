/*
 * HexGrid.h
 *
 * The hexagonal board.
 *
 * Author: Vitor, 2015-05-31
 */

#ifndef HEXSUM_HEXGRID_H_
#define HEXSUM_HEXGRID_H_

#include <vector>

#include "Hex.h"

class HexGrid {
public:
	static constexpr int DIRECTION_COUNT = 6;

	HexGrid(int n, int m);

	// Returns the hex at (q, r). Outside the board it returns an "invalid"
	// hex that is never empty and holds no unit or tower.
	Hex& At(int q, int r);
	Hex& At(int index);
	Hex& GetNeighbor(const Hex& hex, int direction);
	bool IsValid(int q, int r) const;
	int Size() const;

	void Render();
	void UnhighlightAll();

	const int n;
	const int m;

private:
	void Populate();
	int RowOffset(int r) const;

	std::vector<Hex> hexagons;
	Hex invalidHex;
};

#endif /* HEXSUM_HEXGRID_H_ */
