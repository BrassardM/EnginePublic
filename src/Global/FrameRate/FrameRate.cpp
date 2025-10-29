#include "FrameRate.h"
#include <SDL3\SDL.h>
#include <iostream>

FrameRate::FrameRate(int framerate) : period_{ (Uint64)(1000000000) / (Uint64)(framerate) }, lastTicks_{ 0 }
{
	lastTicks_ = SDL_GetTicksNS();
}

FrameRate::~FrameRate()
{
}

int& FrameRate::getFrame()
{
	return nFrame_;
}

void FrameRate::operator()()
{
	Uint64 currentTicks = SDL_GetTicksNS();
	Uint64 timeElapsed = currentTicks - lastTicks_;
	

	if (timeElapsed < period_) {
		Uint64 delay = period_ - timeElapsed;
		SDL_DelayPrecise(period_-timeElapsed);
	}
	lastTicks_ = SDL_GetTicksNS();

	std::cout << timeElapsed/1000000 << '\n';

	nFrame_++;
}