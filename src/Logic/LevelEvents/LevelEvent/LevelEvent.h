#include "../LevelEventsStructs/LevelEventsStructs.h"
#pragma once
class LevelEvent {
public:
	LevelEvent(LevelEventID lID, bool reusable = false);
	virtual ~LevelEvent() = default;

	virtual bool execute() = 0; //TRUE when over FALSE when still persisting

	virtual void reset() = 0;

	bool reusable();

	LevelEventID getID();
private:
	LevelEventID levelID;
	bool _reusable;
};