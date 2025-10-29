#include <map>
#include "LevelEvent/LevelEvent.h"
#pragma once
class LevelEvents {
public:
	LevelEvents();
	~LevelEvents();

	void addLevel(LevelEvent* le);

	LevelEvent* getLevel(LevelEventID id);

private:
	std::map <LevelEventID,LevelEvent*> levelEvents;
};