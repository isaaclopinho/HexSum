/*
 * Constants.h
 *
 * Gameplay constants: highlight colors and mana costs.
 *
 * Author: Vitor, 2015-06-05
 */

#ifndef HEXSUM_CONSTANTS_H_
#define HEXSUM_CONSTANTS_H_

#include "Hex.h"
#include "Player.h"

namespace Constants {

constexpr Hex::Color MOVE_RANGE = Hex::LIGHT_GREEN;
constexpr Hex::Color ATTACK_RANGE = Hex::YELLOW;
constexpr Hex::Color ATTACK_UNIT = Hex::ORANGE;
constexpr Hex::Color SPECIAL_ABILITY_RANGE = Hex::CYAN;

constexpr int INITIAL_MANA = 3;
constexpr int SOLDIER_MANA_COST = 4;
constexpr int ARCHER_MANA_COST = 3;
constexpr int CLERIC_MANA_COST = 5;

constexpr const char* FONT = "font/mask.ttf";

// Hex color that marks a hex as belonging to a team.
inline Hex::Color TeamHexColor(Player::Color color) {
	switch (color) {
	case Player::RED:
		return Hex::RED;
	case Player::BLUE:
		return Hex::BLUE;
	case Player::GREEN:
		return Hex::GREEN;
	case Player::PURPLE:
		return Hex::PURPLE;
	}
	return Hex::RED;
}

} // namespace Constants

#endif /* HEXSUM_CONSTANTS_H_ */
