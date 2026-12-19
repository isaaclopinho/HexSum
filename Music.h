/*
 * Music.h
 *
 * Background music, played on the mixer's single music track.
 *
 * Author: Isaac, 2015-05-23
 */

#ifndef MUSIC_H_
#define MUSIC_H_

#include <SDL3_mixer/SDL_mixer.h>

#include <string>

class Music {
public:
	Music() = default;
	explicit Music(const std::string& file);

	void Open(const std::string& file);
	// extraLoops: 0 = play once, -1 = loop forever.
	void Play(int extraLoops = -1);
	void Stop();
	bool IsOpen() const;
	// volume: 0-128, as in SDL_mixer 2.
	void SetVolume(int volume);

private:
	MIX_Audio* music = nullptr;
};

#endif /* MUSIC_H_ */
