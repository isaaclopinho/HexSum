/*
 * State.cpp
 *
 * Author: Isaac
 */

#include "State.h"

#include "InputManager.h"

bool State::QuitRequested() const {
	return quitRequested || InputManager::GetInstance().QuitRequested();
}

bool State::PopRequested() const {
	return popRequested;
}

void State::AddObject(GameObject* object) {
	objects.emplace_back(object);
}

void State::AddUIElement(UIElement* element) {
	uiElements.emplace_back(element);
}

void State::UpdateObjects(float dt) {
	// Index loop: objects may add new objects while updating.
	for (size_t i = 0; i < objects.size(); i++) {
		objects[i]->Update(dt);
		if (objects[i]->IsDead()) {
			objects.erase(objects.begin() + i);
			i--; // the next object moved into slot i
		}
	}
}

void State::RenderObjects() {
	for (auto& object : objects) {
		object->Render();
	}
}

void State::UpdateUIElements(float dt) {
	for (auto& element : uiElements) {
		element->Update(dt);
	}
}

void State::RenderUIElements() {
	for (auto& element : uiElements) {
		element->Render();
	}
}
