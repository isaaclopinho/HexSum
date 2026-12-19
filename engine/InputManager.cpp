/*
 * InputManager.cpp
 *
 * Author: Isaac, 2015-04-23
 */

#include "InputManager.h"

#include "Camera.h"
#include "Game.h"

InputManager& InputManager::GetInstance() {
	static InputManager instance;
	return instance;
}

bool InputManager::ValidButton(int button) {
	return button >= 0 && button < MOUSE_BUTTON_COUNT;
}

void InputManager::Update() {
	quitRequested = false;
	updateCounter++;

	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		switch (event.type) {
		case SDL_EVENT_QUIT:
			quitRequested = true;
			break;
		case SDL_EVENT_MOUSE_BUTTON_DOWN:
			if (ValidButton(event.button.button)) {
				mouseState[event.button.button] = true;
				mousePressFrame[event.button.button] = updateCounter;
			}
			break;
		case SDL_EVENT_MOUSE_BUTTON_UP:
			if (ValidButton(event.button.button)) {
				mouseState[event.button.button] = false;
				mouseReleaseFrame[event.button.button] = updateCounter;
			}
			break;
		case SDL_EVENT_KEY_DOWN:
			if (!event.key.repeat) {
				keyState[event.key.key] = true;
				keyPressFrame[event.key.key] = updateCounter;
			}
			break;
		case SDL_EVENT_KEY_UP:
			keyState[event.key.key] = false;
			keyReleaseFrame[event.key.key] = updateCounter;
			break;
		default:
			break;
		}
	}

	// After the events, so the position matches this frame's clicks.
	// Window pixels -> logical resolution (accounts for scaling and letterbox).
	float windowX, windowY, x, y;
	SDL_GetMouseState(&windowX, &windowY);
	SDL_RenderCoordinatesFromWindow(Game::GetInstance()->GetRenderer(), windowX, windowY, &x, &y);
	mouseX = static_cast<int>(x);
	mouseY = static_cast<int>(y);
}

bool InputManager::HappenedThisFrame(const std::unordered_map<int, int>& frames, int key) const {
	auto it = frames.find(key);
	return it != frames.end() && it->second == updateCounter;
}

bool InputManager::KeyPress(int key) const {
	return HappenedThisFrame(keyPressFrame, key);
}

bool InputManager::KeyRelease(int key) const {
	return HappenedThisFrame(keyReleaseFrame, key);
}

bool InputManager::IsKeyDown(int key) const {
	auto it = keyState.find(key);
	return it != keyState.end() && it->second;
}

bool InputManager::MousePress(int button) const {
	return ValidButton(button) && mousePressFrame[button] == updateCounter;
}

bool InputManager::MouseRelease(int button) const {
	return ValidButton(button) && mouseReleaseFrame[button] == updateCounter;
}

bool InputManager::IsMouseDown(int button) const {
	return ValidButton(button) && mouseState[button];
}

int InputManager::GetMouseX() const {
	return mouseX;
}

int InputManager::GetMouseY() const {
	return mouseY;
}

Point InputManager::GetMouseWorldPosition() const {
	return Camera::ScreenToWorld(Point(static_cast<float>(mouseX), static_cast<float>(mouseY)));
}

bool InputManager::QuitRequested() const {
	return quitRequested;
}
