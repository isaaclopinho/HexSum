/*
 * State.cpp
 *
 * Author: Isaac
 */

#include "State.h"

#include <algorithm>

#include "Collision.h"
#include "Color.h"
#include "Draw.h"
#include "InputManager.h"

namespace {

constexpr float DEGREES_TO_RADIANS = 3.14159265f / 180;

bool LayersMatch(const GameObject& a, const GameObject& b) {
	return (a.collisionLayer & b.collisionMask) != 0 && (b.collisionLayer & a.collisionMask) != 0;
}

bool Overlap(const GameObject& a, const GameObject& b) {
	if (a.rotation == 0 && b.rotation == 0) {
		return a.box.Intersects(b.box);
	}
	return Collision::IsColliding(a.box, b.box, a.rotation * DEGREES_TO_RADIANS, b.rotation * DEGREES_TO_RADIANS);
}

} // namespace

bool State::QuitRequested() const {
	return quitRequested || InputManager::GetInstance().QuitRequested();
}

bool State::PopRequested() const {
	return popRequested;
}

GameObject& State::AddObject(std::unique_ptr<GameObject> object) {
	objects.push_back(std::move(object));
	return *objects.back();
}

UIElement& State::AddUIElement(std::unique_ptr<UIElement> element) {
	uiElements.push_back(std::move(element));
	return *uiElements.back();
}

const std::vector<std::unique_ptr<GameObject>>& State::GetObjects() const {
	return objects;
}

void State::UpdateObjects(float dt) {
	// Index loop: objects may add new objects while updating.
	for (size_t i = 0; i < objects.size(); i++) {
		objects[i]->Update(dt);
	}
	objects.erase(std::remove_if(objects.begin(), objects.end(),
	                             [](const std::unique_ptr<GameObject>& object) { return object->IsDead(); }),
	              objects.end());
}

void State::FixedUpdateObjects(float dt) {
	for (size_t i = 0; i < objects.size(); i++) {
		objects[i]->FixedUpdate(dt);
	}
}

void State::DetectCollisions() {
	for (size_t i = 0; i < objects.size(); i++) {
		for (size_t j = i + 1; j < objects.size(); j++) {
			GameObject& a = *objects[i];
			GameObject& b = *objects[j];
			// Checked per pair: a collision may change layers or destroy an object.
			if (a.IsDead() || b.IsDead() || !LayersMatch(a, b) || !Overlap(a, b)) {
				continue;
			}
			a.NotifyCollision(b);
			b.NotifyCollision(a);
		}
	}
}

void State::RenderObjects() {
	std::vector<GameObject*> drawOrder;
	drawOrder.reserve(objects.size());
	for (auto& object : objects) {
		drawOrder.push_back(object.get());
	}
	std::stable_sort(drawOrder.begin(), drawOrder.end(),
	                 [](const GameObject* a, const GameObject* b) { return a->zOrder < b->zOrder; });
	for (GameObject* object : drawOrder) {
		object->Render();
	}
}

void State::RenderObjectBoxes() const {
	for (const auto& object : objects) {
		// Colliders in green, everything else in gray.
		SDL_Color color = object->collisionLayer != 0 ? Color::Make(80, 255, 80) : Color::Make(150, 150, 150);
		Draw::RectOutline(object->box, color);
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
