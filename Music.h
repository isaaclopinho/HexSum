/*
 * Music.h
 *
 *  Created on: 23/05/2015
 *      Author: Isaac
 *
 * Background music, played on the mixer's music track.
 */

#ifndef MUSIC_H_
#define MUSIC_H_

#include <SDL3_mixer/SDL_mixer.h>
#include <string>


class Music {
private:
	MIX_Audio* music;
public:
	Music();
	Music(std::string file);

	// times: extra repetitions (0 = play once, -1 = loop forever).
	void Play(int);
	void Stop();
	void Open(std::string);
	bool IsOpen();
	// volume: 0-128, as in SDL_mixer 2.
	void SetVolume(int);
};

#endif /* MUSIC_H_ */
