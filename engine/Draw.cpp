/*
 * Draw.cpp
 *
 * Author: Isaac
 */

#include "Draw.h"

#include "Game.h"

namespace {

SDL_FRect ToScreen(const Rect& rect, Space space) {
	Point position = Camera::ToScreen(rect.x, rect.y, space);
	return SDL_FRect{ position.x, position.y, rect.w, rect.h };
}

SDL_Renderer* PrepareRenderer(SDL_Color color) {
	SDL_Renderer* renderer = Game::GetInstance()->GetRenderer();
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
	SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
	return renderer;
}

} // namespace

void Draw::FillRect(const Rect& rect, SDL_Color color, Space space) {
	SDL_FRect area = ToScreen(rect, space);
	SDL_RenderFillRect(PrepareRenderer(color), &area);
}

void Draw::RectOutline(const Rect& rect, SDL_Color color, Space space) {
	SDL_FRect area = ToScreen(rect, space);
	SDL_RenderRect(PrepareRenderer(color), &area);
}
