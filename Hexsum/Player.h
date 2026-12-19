/*
 * Player.h
 *
 *  Created on: Jun 11, 2015
 *      Author: Vitor
 *
 * A player: team color and king.
 */

#ifndef HEXSUM_PLAYER_H_
#define HEXSUM_PLAYER_H_

#include "../GameObject.h"

class Player {
public:
	enum Color {
		RED,
		BLUE,
		GREEN,
		PURPLE
	};

	Player(Color color);
	void SetKing(GameObject* king);

	Color color;
	// Not owned: the King unit lives in the ArenaState object array.
	GameObject* king;
};

#endif /* HEXSUM_PLAYER_H_ */
