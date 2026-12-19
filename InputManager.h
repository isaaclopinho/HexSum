/*
 * InputManager.h
 *
 * Keyboard and mouse state, updated once per frame from SDL events.
 *
 * Author: Isaac, 2015-04-23
 */

#ifndef INPUTMANAGER_H_
#define INPUTMANAGER_H_

#include <SDL3/SDL.h>

#include <unordered_map>

constexpr int LEFT_ARROW_KEY = SDLK_LEFT;
constexpr int RIGHT_ARROW_KEY = SDLK_RIGHT;
constexpr int UP_ARROW_KEY = SDLK_UP;
constexpr int DOWN_ARROW_KEY = SDLK_DOWN;
constexpr int ESCAPE_KEY = SDLK_ESCAPE;
constexpr int LEFT_MOUSE_BUTTON = SDL_BUTTON_LEFT;

class InputManager {
public:
	static InputManager& GetInstance();

	void Update();

	// True only on the frame the key/button went down (Press) or up (Release).
	bool KeyPress(int key) const;
	bool KeyRelease(int key) const;
	bool IsKeyDown(int key) const;
	bool MousePress(int button) const;
	bool MouseRelease(int button) const;
	bool IsMouseDown(int button) const;

	int GetMouseX() const;
	int GetMouseY() const;
	bool QuitRequested() const;

private:
	static constexpr int MOUSE_BUTTON_COUNT = 6;

	InputManager() = default;

	bool mouseState[MOUSE_BUTTON_COUNT] = {};
	int mouseUpdate[MOUSE_BUTTON_COUNT] = {};
	std::unordered_map<int, bool> keyState;
	std::unordered_map<int, int> keyUpdate;

	bool quitRequested = false;
	int mouseX = 0;
	int mouseY = 0;
	int updateCounter = 0;

	static bool ValidButton(int button);
};

#endif /* INPUTMANAGER_H_ */
