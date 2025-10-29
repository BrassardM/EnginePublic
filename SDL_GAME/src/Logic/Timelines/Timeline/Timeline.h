#include "../../Moving/Moving.h"
#include "../../Moving/Moving.cpp"
#include <vector>
#pragma once
struct Keyframe {
	float value;
	unsigned int length = 1;
	FunctionType ft = FunctionType::LINEAR;
};

class Timeline {
public:
	Timeline(std::vector<Keyframe> kfs, bool loop = false);
	~Timeline();

	float operator*();
	void play();
	void stop();
private:
	std::vector<Moving<float>> keyframes;
	
	float startval;
	bool _loop;
	const unsigned int nStates;
	unsigned int currState;
	bool started;
};