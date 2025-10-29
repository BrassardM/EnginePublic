#include "EventHandler.h"
#include "..\..\Files\Settings\Settings.h"
#include "..\Global\CentererGL\CentererGL.h"

EventHandler::EventHandler(bool& isRunning, SDL_Window** window, CentererGL& _cgl) : 
	isRunning_(isRunning), cGl(_cgl), specialEvents(isRunning, window,cGl)
{
	Settings settings;
	for (int i{}; i < NINPUTS; i++) {
		keys[i] = settings[i];
	}
}

EventHandler::~EventHandler()
{
}

bool* EventHandler::handleAndReturnInstructions(SDL_Event& event)
{
	while (SDL_PollEvent(&event)) {
		if (event.type == SDL_EVENT_KEY_DOWN) {
			specialEvents.checkAndAct(event.key.key, false);
			int i{};
			for (EventHandlerComponent::Key key : keys) {
				if (key == event.key.key) {
					events.down(i);
				}
				i++;
			}
		}
		else if (event.type == SDL_EVENT_KEY_UP) {
			specialEvents.checkAndAct(event.key.key, true);
			int i{};
			for (EventHandlerComponent::Key key : keys) {
				if (key == event.key.key) {
					events.up(i);
				}
				i++;
			}
		}
		else if (event.type == SDL_EVENT_QUIT) {
			isRunning_ = false;
		}
		else if (event.type == SDL_EVENT_WINDOW_RESIZED) {
			cGl.center();
		}
	}
	return *events;
}
