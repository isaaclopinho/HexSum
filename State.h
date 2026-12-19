/*
 * State.h
 *
 * A game screen (menu, arena, ...). Owns its GameObjects and UI elements.
 */

#ifndef STATE_H_
#define STATE_H_

#include <memory>
#include <vector>

#include "GameObject.h"
#include "Hexsum/UIElement.h"

class State {
protected:
	bool quitRequested;
	bool popRequested;
	std::vector<std::unique_ptr<GameObject>> objectArray;
	std::vector<std::unique_ptr<UIElement>> UIArray;

	virtual void UpdateUIArray(float dt);
	virtual void RenderUIArray();
	virtual void UpdateArray(float dt);
	virtual void RenderArray();

public:
	State();
	virtual ~State();

	bool QuitRequested();
	bool PopRequested();

	virtual void Pause() = 0;
	virtual void Resume() = 0;
	virtual void Update(float dt) = 0;
	virtual void Render() = 0;

	// Both take ownership of the pointer.
	virtual void AddUIElement(UIElement* element);
	virtual void AddObject(GameObject* object);
};

#endif /* STATE_H_ */
