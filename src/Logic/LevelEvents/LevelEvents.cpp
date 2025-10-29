#include "LevelEvents.h"

LevelEvents::LevelEvents()
{
	levelEvents[0] = nullptr;
}

LevelEvents::~LevelEvents()
{
	for (std::pair<LevelEventID,LevelEvent*> le : levelEvents) {
		delete le.second;
	}
}

void LevelEvents::addLevel(LevelEvent* le)
{
	levelEvents[le->getID()] = le;
}

LevelEvent* LevelEvents::getLevel(LevelEventID id)
{
	return levelEvents[id];
}
