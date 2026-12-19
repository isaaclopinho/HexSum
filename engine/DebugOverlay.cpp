/*
 * DebugOverlay.cpp
 *
 * Author: Isaac
 */

#include "DebugOverlay.h"

#include <string>

#include "Color.h"
#include "Draw.h"
#include "Game.h"

void DebugOverlay::Toggle() {
	visible = !visible;
}

void DebugOverlay::SetVisible(bool visible) {
	this->visible = visible;
}

bool DebugOverlay::IsVisible() const {
	return visible;
}

void DebugOverlay::Update(float dt) {
	sampleTime += dt;
	sampleFrames++;
	if (sampleTime >= FPS_SAMPLE_TIME) {
		fps = sampleFrames / sampleTime;
		sampleTime = 0;
		sampleFrames = 0;
	}
}

void DebugOverlay::Render(const State& state) const {
	if (!visible) {
		return;
	}
	state.RenderObjectBoxes();

	const std::string lines[] = {
		"FPS " + std::to_string(static_cast<int>(fps + 0.5f)),
		"Objects " + std::to_string(state.GetObjects().size()),
		"Camera " + std::to_string(static_cast<int>(Camera::position.x)) + ", " +
			std::to_string(static_cast<int>(Camera::position.y)),
		"F3 debug  F11 fullscreen",
	};
	constexpr float LINE_HEIGHT = SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE + 4;
	constexpr float PADDING = 6;
	const int lineCount = static_cast<int>(sizeof(lines) / sizeof(lines[0]));
	// Bottom-left corner, where games rarely put their HUD.
	const float panelHeight = PADDING * 2 + LINE_HEIGHT * lineCount;
	const float panelY = Game::GetInstance()->GetHeight() - panelHeight;
	Draw::FillRect(Rect(0, panelY, 220, panelHeight), Color::Make(0, 0, 0, 170), Space::SCREEN);

	SDL_Renderer* renderer = Game::GetInstance()->GetRenderer();
	SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
	for (int i = 0; i < lineCount; i++) {
		SDL_RenderDebugText(renderer, PADDING, panelY + PADDING + i * LINE_HEIGHT, lines[i].c_str());
	}
}
