/*
 * Camera.h
 *
 * The view into the game world. Sprite and Draw render in world space by
 * default (shifted by the camera); HUD and UI render in screen space.
 *
 * Author: Isaac, 2015-04-24
 */

#ifndef CAMERA_H_
#define CAMERA_H_

#include "Geometry.h"

class GameObject;

// Coordinate space of a draw call.
enum class Space {
	WORLD,  // moves with the camera
	SCREEN  // fixed on screen (HUD, menus)
};

class Camera {
public:
	// World coordinate shown at the top-left corner of the screen.
	static Point position;

	// Keeps target centered on screen. Not owned; a GameObject stops being
	// followed automatically when it is destroyed.
	static void Follow(const GameObject* target);
	static void Unfollow();
	static bool IsFollowing(const GameObject* target);
	// Called by Game every frame, after the state's Update.
	static void Update();

	static Point WorldToScreen(const Point& world);
	static Point ScreenToWorld(const Point& screen);
	// Where a point given in space ends up on screen.
	static Point ToScreen(float x, float y, Space space);

private:
	static const GameObject* focus;
};

#endif /* CAMERA_H_ */
