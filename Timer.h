/*
 * Timer.h
 *
 * Accumulates elapsed time in seconds.
 *
 * Author: Isaac, 2015-05-17
 */

#ifndef TIMER_H_
#define TIMER_H_

class Timer {
public:
	void Update(float dt);
	void Restart();
	float Get() const;

private:
	float time = 0;
};

#endif /* TIMER_H_ */
