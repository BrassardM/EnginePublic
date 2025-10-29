#include "SpecialEvents.h"

SpecialEvents::SpecialEvents(bool& isRunning, SDL_Window** window, CentererGL& cGlin) : specialkeys{ SPECIALINPUTS }, running(isRunning), in(window), keyStates{false}, cGl(cGlin), isFS(false)
{

}

SpecialEvents::~SpecialEvents()
{

}

void SpecialEvents::checkAndAct(const Uint32& key, bool up)
{
	if (check(key, up)) {
		act();
	}
}

bool SpecialEvents::check(const Uint32& key, bool up)
{
	if (key == SDLK_KP_ENTER) {
	
	}
	bool out = false;
	int i{};
	for (EventHandlerComponent::Key keyN : specialkeys) {
		if (keyN == key) {
			if (up) {
				keyStates[i] = false;
			}
			else if (keyStates[i] != true) {
				out = true;
				keyStates[i] = true;
			}
		}
		i++;
	}
	return out;
}

void SpecialEvents::act()
{ // change for all special inputs
	if ((keyStates[0] == true || keyStates[1] == true)) {
		if (keyStates[2] == true) {
			isFS = not(isFS);
			SDL_SetWindowFullscreen(*in, isFS);
		}
		else if (keyStates[3] == true) {
			running = false;
		}
	}
}
