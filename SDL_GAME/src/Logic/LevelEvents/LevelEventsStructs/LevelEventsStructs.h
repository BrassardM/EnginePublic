#pragma once
typedef short unsigned int LevelEventID;

struct LevelEventTile {
	LevelEventID lid = 0;
	bool used = false;
};