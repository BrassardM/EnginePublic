#include "Events.h"

EventHandlerComponent::Events::Events() : events{ false }
{
}

EventHandlerComponent::Events::~Events()
{
}

void EventHandlerComponent::Events::up(int x)
{
	events[x] = false;
}

void EventHandlerComponent::Events::down(int x)
{
	events[x] = true;
}

bool* EventHandlerComponent::Events::operator*()
{
	return events;
}
