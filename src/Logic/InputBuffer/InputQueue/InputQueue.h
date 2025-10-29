#pragma once
#include "../../../Constants.h"
namespace InputbufferComponent {
	class InputQueue {
	public:
		InputQueue();
		~InputQueue();

		void emplaceInQ(bool* add);
		bool* operator[](int index);
	private:
		bool inputQ[INPUTBUFFERSIZE][NINPUTS];
		int frontposition_;
	};
}