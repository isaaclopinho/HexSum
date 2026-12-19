/*
 * Hex.h
 *
 *  Created on: May 31, 2015
 *      Author: Vitor
 *
 * One cell of the hexagonal grid (axial coordinates q, r).
 */

#ifndef HEXSUM_HEX_H_
#define HEXSUM_HEX_H_

#include "../GameObject.h"
#include "../Geometry.h"
#include "../Sprite.h"

class Hex {
public:
	enum Cor {
		VERMELHO,
		AZUL,
		VERDE,
		ROXO,
		BEGE,
		AMARELO,
		PADRAO,
		CIANO,
		LARANJA,
		VERDECLARO
	};

	Hex(int q, int r);

	int GetQ();
	int GetR();
	int GetS();
	void Render();
	void Update();

	bool operator==(const Hex& a);
	bool operator!=(const Hex& a);

	void Highlight(Cor cor);
	void UnHighlight();
	void SetOriginalHeight(int altura);

	bool isEmpty;
	bool isTower;
	Point center;
	Cor originalColor;
	Cor color;
	Rect box;

	// Not owned: the unit/tower standing on this hex, if any.
	GameObject* unit;
	GameObject* tower;
	float height;
	float originalHeight;
	Sprite sp;

private:
	const int q, r;
};

#endif /* HEXSUM_HEX_H_ */
