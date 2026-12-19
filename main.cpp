/*
 * main.cpp
 *
 * Author: Isaac, 2015-03-31
 */

#include <SDL3/SDL_main.h>

#include "Game.h"
#include "Hexsum/MenuState.h"

int main(int /*argc*/, char** /*argv*/) {
	Game game("HexSum", 1280, 768);
	game.Push(new MenuState());
	game.Run();
	return 0;
}
