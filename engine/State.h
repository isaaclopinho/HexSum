/*
 * State.h
 *
 * A game screen (menu, level, ...). Owns its GameObjects and UI elements.
 *
 * Author: Isaac
 */

#ifndef STATE_H_
#define STATE_H_

#include <memory>
#include <utility>
#include <vector>

#include "GameObject.h"
#include "UIElement.h"

class State {
public:
	virtual ~State() = default;

	// Once per frame, with the frame time: input and per-frame logic.
	virtual void Update(float dt) = 0;
	// At a fixed rate (Game::FIXED_DELTA_TIME), possibly several times per
	// frame: movement and physics. Read held keys here (IsKeyDown), not
	// presses (KeyPress), which would fire once per step.
	virtual void FixedUpdate(float /*dt*/) {}
	virtual void Render() = 0;
	virtual void Pause() {}
	virtual void Resume() {}
	// An overlay (e.g. a pause menu) is drawn on top of the state below it.
	virtual bool IsOverlay() const { return false; }

	bool QuitRequested() const;
	bool PopRequested() const;

	// Takes ownership and returns the object.
	GameObject& AddObject(std::unique_ptr<GameObject> object);
	UIElement& AddUIElement(std::unique_ptr<UIElement> element);

	// Creates an object owned by the state: auto& ball = CreateObject<Ball>(...);
	template <typename T, typename... Args>
	T& CreateObject(Args&&... args) {
		auto object = std::make_unique<T>(std::forward<Args>(args)...);
		T& reference = *object;
		AddObject(std::move(object));
		return reference;
	}

	template <typename T, typename... Args>
	T& CreateUIElement(Args&&... args) {
		auto element = std::make_unique<T>(std::forward<Args>(args)...);
		T& reference = *element;
		AddUIElement(std::move(element));
		return reference;
	}

	const std::vector<std::unique_ptr<GameObject>>& GetObjects() const;
	// Outlines every object's box (used by the debug overlay).
	void RenderObjectBoxes() const;

protected:
	// Updates every object, then removes the dead ones.
	void UpdateObjects(float dt);
	void FixedUpdateObjects(float dt);
	// Calls NotifyCollision on every pair of overlapping objects whose
	// collision layers match (see GameObject::collisionLayer).
	void DetectCollisions();
	// Draws the objects in zOrder (equal zOrder: insertion order).
	void RenderObjects();
	void UpdateUIElements(float dt);
	void RenderUIElements();

	bool quitRequested = false;
	bool popRequested = false;
	std::vector<std::unique_ptr<GameObject>> objects;
	std::vector<std::unique_ptr<UIElement>> uiElements;
};

#endif /* STATE_H_ */
