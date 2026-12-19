/*
 * MatchSettings.h
 *
 * Choices made in SelectState (kings and arena), passed to ArenaState.
 *
 * Author: Thiago, 2015-06-22
 */

#ifndef HEXSUM_MATCHSETTINGS_H_
#define HEXSUM_MATCHSETTINGS_H_

#include "Player.h"

enum class ArenaType {
	FOREST,
	ICE,
	CASTLE
};

struct MatchSettings {
	Player::Color king1 = Player::RED;
	Player::Color king2 = Player::BLUE;
	ArenaType arena = ArenaType::FOREST;
};

#endif /* HEXSUM_MATCHSETTINGS_H_ */
