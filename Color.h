/*
 * Color.h
 *
 *  Created on: 13/06/2015
 *      Author: Isaac
 *
 * Helper to build an SDL_Color.
 */

#ifndef COLOR_H_
#define COLOR_H_

#include <SDL3/SDL.h>

class Color {
public:
	static SDL_Color GetColor(int r, int g, int b, int a) {
		SDL_Color color;
		color.r = r;
		color.g = g;
		color.b = b;
		color.a = a;
		return color;
	}
};

#endif /* COLOR_H_ */
