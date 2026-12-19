/*
 * Image.h
 *
 * Static UI image.
 *
 * Author: Isaac, 2015-06-12
 */

#ifndef HEXSUM_IMAGE_H_
#define HEXSUM_IMAGE_H_

#include <string>

#include "../engine/UIElement.h"

class Image : public UIElement {
public:
	Image(int x, int y, const std::string& file);
};

#endif /* HEXSUM_IMAGE_H_ */
