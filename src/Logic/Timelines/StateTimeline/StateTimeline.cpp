#include "StateTimeline.h"

StateTimeline::StateTimeline(std::vector<int> lengths, bool loop) : nStates((lengths.size() - 1)), currState(0), _loop(loop), started(false) {
	for (int i{}; i < lengths.size() - 1; i++) {
		states.push_back({ i, i + 1, (unsigned int)lengths[i], FunctionType::CONSTANT });
	}
	if (loop) {
		states.push_back({ (int) nStates,0, (unsigned int)lengths[nStates], FunctionType::CONSTANT });
	}
	else {
		states.push_back({ (int)lengths.size() - 1, (int)lengths.size(), (unsigned int)lengths[lengths.size() - 1], FunctionType::CONSTANT });
	}
}

StateTimeline::StateTimeline(unsigned int statesn, int length, bool loop) : nStates{ statesn - 1 }, currState(0), _loop(loop), started(false)
{
	for (int i{}; i < nStates; i++) {
		states.push_back({ i, i + 1, (unsigned int)length, FunctionType::CONSTANT });
	}
	if (loop) {
		states.push_back({ (int)nStates,0, (unsigned int)length, FunctionType::CONSTANT });
	}
	else {
		states.push_back({ (int)nStates, (int)nStates + 1, (unsigned int)length, FunctionType::CONSTANT });
	}
}

StateTimeline::~StateTimeline()
{
}

int StateTimeline::operator*()
{
	if (started = false) {
		return 0;
	}
	else {
		if (states[currState].hasEnded()) {
			if (currState >= nStates) {
				if (_loop) {
					currState += 1;
					currState %= nStates + 1;
					states[currState].play();
				}
			}
			else {
				currState += 1;
				states[currState].play();
			}
		}
		return *states[currState];
	}
}

void StateTimeline::play()
{
	started = true;
	currState = 0;
	states[currState].play();
}

void StateTimeline::stop()
{
	started = false;
}
