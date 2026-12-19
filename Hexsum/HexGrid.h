/*
 * HexGrid.h
 *
 *  Created on: May 31, 2015
 *      Author: Vitor
 *
 * The hexagonal board.
 */

#ifndef HEXSUM_HEXGRID_H_
#define HEXSUM_HEXGRID_H_

#include <vector>

#include "Hex.h"

class HexGrid {
public:
	HexGrid(int n, int m);

	void PopulateGrid();
	// Returns the hex at (q, r). Outside the board it returns an "invalid"
	// hex that is never empty and holds no unit or tower.
	Hex& At(int q, int r);
	Hex& At(int indice);
	int size();
	Hex& GetNeighbor(Hex hex, int direction);
	static Hex Hex_Add(Hex a, Hex b);
	void GridUpdate();
	void GridRender();
	void UnHighlightAll();
	bool HexValido(Hex hex);

	const int n, m;
	static std::vector<Hex> hex_directions;

private:
	std::vector<Hex> hexagons;
	Hex invalidHex;

	int RecursivaBR(int b, int r);
};

#endif /* HEXSUM_HEXGRID_H_ */
