#include "InputQueue.h"

InputbufferComponent::InputQueue::InputQueue() : inputQ{ {false} }, frontposition_(0)
{
}

InputbufferComponent::InputQueue::~InputQueue()
{
}

void InputbufferComponent::InputQueue::emplaceInQ(bool* add)
{
	for (int i{}; i < NINPUTS; i++) {
		inputQ[frontposition_][i] = add[i];
	}
	frontposition_ = (frontposition_ + 1) % INPUTBUFFERSIZE;
}

bool* InputbufferComponent::InputQueue::operator[](int index)
{
	return inputQ[(index) % INPUTBUFFERSIZE];
}
