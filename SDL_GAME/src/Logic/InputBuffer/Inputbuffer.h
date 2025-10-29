#include "..\..\Control\EventHandler\Events\Events.h"
#include "InputQueue\InputQueue.h"
#pragma once

class Inputbuffer {
	public:
		Inputbuffer();
		~Inputbuffer();

		void newinput(bool* toAdd);
		bool* operator*();

	private:
		bool out[NINPUTS];
		InputbufferComponent::InputQueue buffer;
};