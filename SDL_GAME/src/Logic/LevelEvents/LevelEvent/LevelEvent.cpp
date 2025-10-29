#include "LevelEvent.h"

LevelEvent::LevelEvent(LevelEventID lID, bool reusable) : levelID(lID), _reusable(reusable)
{
}

LevelEventID LevelEvent::getID()
{
	return levelID;
}
bool LevelEvent::reusable()
{
	return _reusable;
}
