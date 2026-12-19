/*
 * Sprite.cpp
 *
 * Author: Isaac
 */

#include "Sprite.h"

#include "Game.h"
#include "Resources.h"

Sprite::Sprite(const std::string& file, int frameCount, float frameTime)
	: frameCount(frameCount), frameTime(frameTime) {
	Open(file);
}

Sprite::Sprite(const std::string& file, int frameCount, int rows, int cols, float frameTime)
	: frameCount(frameCount), rows(rows), cols(cols), frameTime(frameTime) {
	Open(file);
}

void Sprite::Open(const std::string& file) {
	texture = Resources::GetImage(file);
	if (texture != nullptr) {
		float w, h;
		SDL_GetTextureSize(texture, &w, &h);
		width = static_cast<int>(w);
		height = static_cast<int>(h);
	}

	if (rows == 1) {
		SetClip(0, 0, static_cast<float>(width / frameCount), static_cast<float>(height));
	} else {
		SetClip(0, 0, static_cast<float>(width / cols), static_cast<float>(height / rows));
	}
}

void Sprite::Update(float dt) {
	timeElapsed += dt;
	if (timeElapsed > frameTime) {
		currentFrame++;
		if (currentFrame == frameCount) {
			currentFrame = 0;
		}
		SetFrame(currentFrame);
		timeElapsed = 0;
	}
}

void Sprite::Render(float x, float y, float angle, Space space) {
	Point position = Camera::ToScreen(x, y, space);
	SDL_FRect destination = { position.x, position.y, clipRect.w * scaleX, clipRect.h * scaleY };
	SDL_FlipMode flip = flipped ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
	if (!SDL_RenderTextureRotated(Game::GetInstance()->GetRenderer(), texture, &clipRect, &destination,
	                              angle, nullptr, flip)) {
		SDL_Log("Sprite::Render: %s", SDL_GetError());
	}
}

void Sprite::SetClip(float x, float y, float w, float h) {
	clipRect = { x, y, w, h };
}

void Sprite::SetGrid(int rows, int cols) {
	this->rows = rows;
	this->cols = cols;
}

void Sprite::SetFrame(int frame) {
	currentFrame = frame;
	if (rows == 1) {
		int frameWidth = width / frameCount;
		SetClip(static_cast<float>(frameWidth * currentFrame), 0, static_cast<float>(frameWidth),
		        static_cast<float>(height));
	} else {
		float frameWidth = static_cast<float>(width / cols);
		float frameHeight = static_cast<float>(height / rows);
		SetClip((currentFrame % cols) * frameWidth, (currentFrame / cols) * frameHeight, frameWidth, frameHeight);
	}
}

void Sprite::SetFrameCount(int frameCount) {
	this->frameCount = frameCount;
}

void Sprite::SetFrameTime(float frameTime) {
	this->frameTime = frameTime;
}

void Sprite::SetFlipped(bool flipped) {
	this->flipped = flipped;
}

void Sprite::SetScale(float scaleX, float scaleY) {
	this->scaleX = scaleX;
	this->scaleY = scaleY;
}

int Sprite::GetWidth() const {
	int frameWidth = (rows == 1) ? width / frameCount : width / cols;
	return static_cast<int>(frameWidth * scaleX);
}

int Sprite::GetHeight() const {
	return static_cast<int>((height / rows) * scaleY);
}

int Sprite::GetCurrentFrame() const {
	return currentFrame;
}

int Sprite::GetFrameCount() const {
	return frameCount;
}

bool Sprite::IsOnLastFrame() const {
	return currentFrame == frameCount - 1;
}

bool Sprite::IsOpen() const {
	return texture != nullptr;
}
