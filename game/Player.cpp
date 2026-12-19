/*
 * Player.cpp
 *
 * Author: Vitor, 2015-06-11
 */

#include "Player.h"

Player::Player(Color color) : color(color) {
}

std::string Player::ColorName(Color color) {
	switch (color) {
	case RED:
		return "red";
	case BLUE:
		return "blue";
	case GREEN:
		return "green";
	case PURPLE:
		return "purple";
	}
	return "red";
}
