/*
 * Player.h
 *
 * A player: team color and king.
 *
 * Author: Vitor, 2015-06-11
 */

#ifndef HEXSUM_PLAYER_H_
#define HEXSUM_PLAYER_H_

#include <string>

#include "../engine/GameObject.h"

class Player {
public:
	enum Color {
		RED,
		BLUE,
		GREEN,
		PURPLE
	};

	explicit Player(Color color);

	// "red", "blue", ... as used in asset file names.
	static std::string ColorName(Color color);

	Color color;
	// Not owned: the King unit lives in the ArenaState object list.
	GameObject* king = nullptr;
};

#endif /* HEXSUM_PLAYER_H_ */
