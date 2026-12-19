/*
 * Sprite.h
 *
 * A texture (shared through Resources) drawn whole or as frames of a
 * sprite sheet, with optional scale and horizontal flip.
 *
 * Author: Isaac
 */

#ifndef SPRITE_H_
#define SPRITE_H_

#include <SDL3/SDL.h>

#include <string>

#include "Camera.h"

class Sprite {
public:
	Sprite() = default;
	// A horizontal strip of frameCount frames, advancing every frameTime seconds.
	Sprite(const std::string& file, int frameCount, float frameTime);
	// A grid of rows x cols frames.
	Sprite(const std::string& file, int frameCount, int rows, int cols, float frameTime);

	void Open(const std::string& file);
	void Update(float dt);
	// (x, y) is the top-left corner; angle in degrees.
	void Render(float x, float y, float angle = 0, Space space = Space::WORLD);

	void SetClip(float x, float y, float w, float h);
	void SetGrid(int rows, int cols);
	void SetFrame(int frame);
	void SetFrameCount(int frameCount);
	void SetFrameTime(float frameTime);
	void SetFlipped(bool flipped);
	void SetScale(float scaleX, float scaleY);

	// Size of one frame, scaled.
	int GetWidth() const;
	int GetHeight() const;
	int GetCurrentFrame() const;
	int GetFrameCount() const;
	bool IsOnLastFrame() const;
	bool IsOpen() const;

private:
	SDL_Texture* texture = nullptr;
	int width = 0;
	int height = 0;
	SDL_FRect clipRect = {};

	int frameCount = 1;
	int rows = 1;
	int cols = 1;
	int currentFrame = 0;
	float frameTime = 1;
	float timeElapsed = 0;

	float scaleX = 1;
	float scaleY = 1;
	bool flipped = false;
};

#endif /* SPRITE_H_ */
