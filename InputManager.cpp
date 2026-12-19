/*
 * InputManager.cpp
 *
 * Author: Isaac, 2015-04-23
 */

#include "InputManager.h"

InputManager& InputManager::GetInstance() {
	static InputManager instance;
	return instance;
}

bool InputManager::ValidButton(int button) {
	return button >= 0 && button < MOUSE_BUTTON_COUNT;
}

void InputManager::Update() {
	float x, y;
	SDL_GetMouseState(&x, &y);
	mouseX = static_cast<int>(x);
	mouseY = static_cast<int>(y);

	quitRequested = false;
	updateCounter++;

	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		switch (event.type) {
		case SDL_EVENT_QUIT:
			quitRequested = true;
			break;
		case SDL_EVENT_MOUSE_BUTTON_DOWN:
		case SDL_EVENT_MOUSE_BUTTON_UP:
			if (ValidButton(event.button.button)) {
				mouseState[event.button.button] = event.type == SDL_EVENT_MOUSE_BUTTON_DOWN;
				mouseUpdate[event.button.button] = updateCounter;
			}
			break;
		case SDL_EVENT_KEY_DOWN:
			if (!event.key.repeat) {
				keyState[event.key.key] = true;
				keyUpdate[event.key.key] = updateCounter;
			}
			break;
		case SDL_EVENT_KEY_UP:
			keyState[event.key.key] = false;
			keyUpdate[event.key.key] = updateCounter;
			break;
		default:
			break;
		}
	}
}

bool InputManager::KeyPress(int key) const {
	return IsKeyDown(key) && keyUpdate.count(key) && keyUpdate.at(key) == updateCounter;
}

bool InputManager::KeyRelease(int key) const {
	return !IsKeyDown(key) && keyUpdate.count(key) && keyUpdate.at(key) == updateCounter;
}

bool InputManager::IsKeyDown(int key) const {
	auto it = keyState.find(key);
	return it != keyState.end() && it->second;
}

bool InputManager::MousePress(int button) const {
	return ValidButton(button) && mouseUpdate[button] == updateCounter && mouseState[button];
}

bool InputManager::MouseRelease(int button) const {
	return ValidButton(button) && mouseUpdate[button] == updateCounter && !mouseState[button];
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

bool InputManager::QuitRequested() const {
	return quitRequested;
}
