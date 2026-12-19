/*
 * Draw.h
 *
 * Simple shape drawing on the game's renderer.
 *
 * Author: Isaac
 */

#ifndef DRAW_H_
#define DRAW_H_

#include <SDL3/SDL.h>

#include "Camera.h"
#include "Geometry.h"

namespace Draw {

void FillRect(const Rect& rect, SDL_Color color, Space space = Space::WORLD);
void RectOutline(const Rect& rect, SDL_Color color, Space space = Space::WORLD);

} // namespace Draw

#endif /* DRAW_H_ */
