/*
 * main.cpp
 *
 * Author: Isaac, 2015-03-31
 */

#include <SDL3/SDL_main.h>

#include "../engine/Game.h"
#include "MenuState.h"

int main(int /*argc*/, char** /*argv*/) {
	Game game("HexSum", 1280, 768);
	game.Push(std::make_unique<MenuState>());
	game.Run();
	return 0;
}
