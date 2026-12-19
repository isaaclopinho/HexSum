/*
 * WinState.cpp
 *
 * Author: Isaac, 2015-07-13
 */

#include "WinState.h"

#include "../engine/Color.h"
#include "../engine/Game.h"
#include "../engine/InputManager.h"
#include "Constants.h"
#include "MenuState.h"

namespace {

// Highest key code checked by "press any key".
constexpr int ANY_KEY_LIMIT = 300;

} // namespace

WinState::WinState(const std::string& winnerText) : background("img/black_background.jpg", 1, 0) {
	this->winnerText = std::make_unique<Text>(Constants::FONT, 80, TextStyle::BLENDED, winnerText,
	                                          Color::Make(255, 255, 255, 0), 450, 330);
}

void WinState::Update(float dt) {
	const InputManager& input = InputManager::GetInstance();
	if (input.KeyPress(ESCAPE_KEY)) {
		quitRequested = true;
		return;
	}
	for (int key = 0; key < ANY_KEY_LIMIT; key++) {
		if (input.KeyPress(key)) {
			Game::GetInstance()->ChangeState(std::make_unique<MenuState>());
			break;
		}
	}
	UpdateObjects(dt);
	UpdateUIElements(dt);
}

void WinState::Render() {
	background.Render(0, 0);
	winnerText->Render();
	RenderObjects();
	RenderUIElements();
}
