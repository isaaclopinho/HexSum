/*
 * Sound.h
 *
 *  Created on: 23/05/2015
 *      Author: Isaac
 *
 * Sound effect; each Play() uses a free mixer track.
 */

#ifndef SOUND_H_
#define SOUND_H_

#include <SDL3_mixer/SDL_mixer.h>
#include <string>

class Sound {
private:
	MIX_Audio* audio;
	MIX_Track* track;

public:
	Sound();
	Sound(std::string file);

	// times: extra repetitions (0 = play once, -1 = loop forever).
	void Play(int);
	void Stop();
	void Open(std::string);
	bool IsOpen();
};

#endif /* SOUND_H_ */
