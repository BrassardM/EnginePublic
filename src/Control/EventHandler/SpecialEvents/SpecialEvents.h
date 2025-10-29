#include "../Key/Key.h"
#include <SDL3/SDL.h>
#include "../../../Constants.h"
#include "../../../Global/CentererGL/CentererGL.h"
#pragma once
class SpecialEvents {
public:
	SpecialEvents(bool& isRunning, SDL_Window** window, CentererGL& cGlIn);
	~SpecialEvents();

	void checkAndAct(const Uint32& key, bool up);
private:
	bool check(const Uint32& key, bool up);
	void act();
	EventHandlerComponent::Key specialkeys[NSPECIALINPUTS];
	bool keyStates[NSPECIALINPUTS];
	bool& running;
	bool isFS;
	SDL_Window** in;
	CentererGL& cGl;
};