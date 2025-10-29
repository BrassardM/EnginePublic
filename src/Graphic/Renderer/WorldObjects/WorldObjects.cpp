#include "WorldObjects.h"

WorldObjects::WorldObjects() : disabled(true)
{
}

void WorldObjects::enable()
{
	disabled = false;
}

void WorldObjects::disable()
{
	disabled = true;
}
