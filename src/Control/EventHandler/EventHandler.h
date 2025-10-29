#include <SDL3\SDL.h>
#include "Events\Events.h"
#include "Key\Key.h"
#include <vector>
#include "../../constants.h"
#include "SpecialEvents\SpecialEvents.h"

#pragma once

class EventHandler {
public:
	EventHandler(bool& isRunning, SDL_Window** window, CentererGL& _cgl);
	~EventHandler();
	
	bool* handleAndReturnInstructions(SDL_Event& event);

private:
	EventHandlerComponent::Key keys[NINPUTS];
	EventHandlerComponent::Events events;
	bool& isRunning_;

	CentererGL& cGl;
	SpecialEvents specialEvents;
	
};