#include "Timeline.h"

Timeline::Timeline(std::vector<Keyframe> kfs, bool loop) : nStates(loop ? (kfs.size() - 1) : (kfs.size() - 2)), currState(0), _loop(loop), startval(kfs[0].value)
{
	for (int i{}; i < kfs.size() - 1; i++) {
		keyframes.push_back({ kfs[i].value, kfs[i + 1].value, kfs[i].length, kfs[i].ft });
	}

	if (loop) {
		keyframes.push_back({ kfs[nStates].value, kfs[0].value,kfs[nStates].length,kfs[kfs.size() - 1].ft });
	}
}

Timeline::~Timeline()
{
}

float Timeline::operator*()
{
	if (started = false){
		return startval;
	}
	else {
		if (keyframes[currState].hasEnded()) {
			if (currState >= nStates) {
				if (_loop) {
					currState += 1;
					currState %= nStates + 1;
					keyframes[currState].play();
				}
			}
			else {
				currState += 1;
				keyframes[currState].play();
			}
		}
		return *keyframes[currState];
	}
}

void Timeline::play()
{
	started = true;
	currState = 0;
	keyframes[currState].play();
}

void Timeline::stop()
{
	started = false;
}
