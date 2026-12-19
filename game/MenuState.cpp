/*
 * MenuState.cpp
 *
 * Author: Isaac, 2015-06-12
 */

#include "MenuState.h"

#include "../engine/Game.h"
#include "../engine/InputManager.h"
#include "SelectState.h"

namespace {

// Highest key code checked by "press any key".
constexpr int ANY_KEY_LIMIT = 300;

} // namespace

MenuState::MenuState() : background("img/menu_background.png", 1, 0), music("music/menu.mp3") {
	music.Play(-1);
	music.SetVolume(80);
}

void MenuState::Update(float dt) {
	const InputManager& input = InputManager::GetInstance();
	if (input.KeyPress(ESCAPE_KEY)) {
		quitRequested = true;
		return;
	}
	for (int key = 0; key < ANY_KEY_LIMIT; key++) {
		if (input.KeyPress(key)) {
			Game::GetInstance()->Push(std::make_unique<SelectState>());
			break;
		}
	}
	UpdateObjects(dt);
	UpdateUIElements(dt);
}

void MenuState::Render() {
	background.Render(0, 0);
	RenderObjects();
	RenderUIElements();
}
