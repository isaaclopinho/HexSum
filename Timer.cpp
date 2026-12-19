/*
 * Timer.cpp
 *
 * Author: Isaac, 2015-05-17
 */

#include "Timer.h"

void Timer::Update(float dt) {
	time += dt;
}

void Timer::Restart() {
	time = 0;
}

float Timer::Get() const {
	return time;
}
