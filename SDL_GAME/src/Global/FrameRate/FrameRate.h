#pragma once
#include <SDL3\SDL.h>

class FrameRate {
public:
	FrameRate(int framerate);
	~FrameRate();

	static int& getFrame();

	void operator()();

private:
	Uint64 lastTicks_;
	Uint64 period_; // "1000/framerate"
	inline static int nFrame_ = 0;
};