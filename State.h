/*
 * State.h
 *
 * A game screen (menu, arena, ...). Owns its GameObjects and UI elements.
 *
 * Author: Isaac
 */

#ifndef STATE_H_
#define STATE_H_

#include <memory>
#include <vector>

#include "GameObject.h"
#include "Hexsum/UIElement.h"

class State {
public:
	virtual ~State() = default;

	virtual void Update(float dt) = 0;
	virtual void Render() = 0;
	virtual void Pause() {}
	virtual void Resume() {}

	bool QuitRequested() const;
	bool PopRequested() const;

	// Both take ownership of the pointer.
	void AddObject(GameObject* object);
	void AddUIElement(UIElement* element);

protected:
	void UpdateObjects(float dt);
	void RenderObjects();
	void UpdateUIElements(float dt);
	void RenderUIElements();

	bool quitRequested = false;
	bool popRequested = false;
	std::vector<std::unique_ptr<GameObject>> objects;
	std::vector<std::unique_ptr<UIElement>> uiElements;
};

#endif /* STATE_H_ */
