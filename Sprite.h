/*
 * Sprite.h
 *
 * A texture (shared through Resources) drawn whole or as frames of a
 * sprite sheet, with optional scale and horizontal flip.
 */

#ifndef SPRITE_H_
#define SPRITE_H_

#include <SDL3/SDL.h>

#include <string>

class Sprite {
private:
	SDL_Texture* texture;
	int width;
	int height;
	SDL_FRect clipRect;

	float timeElapsed;
	float frameTime = 1;

	bool flipped = false;

public:
	int frameCount = 1;
	int rows = 1;
	int cols = 1;
	int currentFrame;
	float scaleX = 1;
	float scaleY = 1;

	Sprite();
	Sprite(std::string file, int frameCount, float frameTime);
	Sprite(std::string file, int frameCount, int rows, int cols, float frameTime);
	virtual ~Sprite();

	void Update(float dt);
	void Open(std::string file);
	void SetClip(float x, float y, float w, float h);
	void Render(float x, float y, float angle);
	int GetWidth();
	int GetHeight();
	bool isOpen();

	void SetIndex(int rows, int cols);
	void SetFrame(int frame);
	void SetFrameCount(int frameCount);
	void SetFrameTime(float frameTime);

	void SetFlipped(bool flipped);
	void SetScaleX(float scale);
	void SetScaleY(float scale);
};

#endif /* SPRITE_H_ */
