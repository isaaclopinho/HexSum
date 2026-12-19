/*
 * DebugOverlay.h
 *
 * Toggleable debug view: FPS, object count and object boxes. Uses SDL's
 * built-in debug font, so it needs no font file.
 *
 * Author: Isaac
 */

#ifndef DEBUGOVERLAY_H_
#define DEBUGOVERLAY_H_

#include "State.h"

class DebugOverlay {
public:
	void Toggle();
	void SetVisible(bool visible);
	bool IsVisible() const;

	// Measures the frame rate; call once per frame.
	void Update(float dt);
	void Render(const State& state) const;

private:
	static constexpr float FPS_SAMPLE_TIME = 0.5f;

	bool visible = false;
	float sampleTime = 0;
	int sampleFrames = 0;
	float fps = 0;
};

#endif /* DEBUGOVERLAY_H_ */
