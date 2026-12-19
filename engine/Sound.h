/*
 * Sound.h
 *
 * Sound effect; each Play() uses a free mixer track, so a Sound can be a
 * temporary: Sound("file.ogg").Play();
 *
 * Author: Isaac, 2015-05-23
 */

#ifndef SOUND_H_
#define SOUND_H_

#include <SDL3_mixer/SDL_mixer.h>

#include <string>

class Sound {
public:
	Sound() = default;
	explicit Sound(const std::string& file);

	void Open(const std::string& file);
	// extraLoops: 0 = play once, -1 = loop forever.
	void Play(int extraLoops = 0);
	void Stop();
	bool IsOpen() const;

private:
	MIX_Audio* audio = nullptr;
	MIX_Track* track = nullptr;
};

#endif /* SOUND_H_ */
