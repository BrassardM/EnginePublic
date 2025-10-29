#include "../../Moving/Moving.h"
#include "../../Moving/Moving.cpp"
#include <vector>
#pragma once
class StateTimeline {
public:
	StateTimeline(std::vector<int> lengths, bool loop = false);
	StateTimeline(unsigned int statesn, int length, bool loop = true);
	~StateTimeline();

	int operator*();
	void play();
	void stop();
private:
	std::vector<Moving<int>> states;

	bool _loop;
	const unsigned int nStates;
	unsigned int currState;
	bool started;
};