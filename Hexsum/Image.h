/*
 * Image.h
 *
 *  Created on: 12/06/2015
 *      Author: Isaac
 *
 * Static UI image.
 */

#ifndef HEXSUM_IMAGE_H_
#define HEXSUM_IMAGE_H_

#include <string>

#include "UIElement.h"

class Image : public UIElement {
public:
	Image(int x, int y, std::string str);
};

#endif /* HEXSUM_IMAGE_H_ */
