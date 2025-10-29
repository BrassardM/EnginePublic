#pragma once
#include "../../../constants.h"

namespace EventHandlerComponent {
	class Events {
	public:
		Events();
		~Events();

		void up(int x);
		void down(int x);

		bool* operator*(); //get array
	private:
		bool events[NINPUTS];
	};
};