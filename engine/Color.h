/*
 * Color.h
 *
 * Helper to build an SDL_Color.
 *
 * Author: Isaac, 2015-06-13
 */

#ifndef COLOR_H_
#define COLOR_H_

#include <SDL3/SDL.h>

namespace Color {

inline SDL_Color Make(Uint8 r, Uint8 g, Uint8 b, Uint8 a = 255) {
	return SDL_Color{ r, g, b, a };
}

} // namespace Color

#endif /* COLOR_H_ */
