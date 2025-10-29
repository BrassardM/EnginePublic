#include "../../LevelEvent.h"
#include "../../../../Level/Level.h"
#include "../../../../Player/Player.h"
#pragma once
class Teleporter : public LevelEvent {
public:
	Teleporter(LevelEventID lid, bool reusable, Level* lvl, Player* player, glm::ivec3 t);
	~Teleporter() override;

	bool execute() override;

	void reset() override;
private:
	bool first;
	glm::ivec3 target;
	Level* level;
	Player* player;
	unsigned int state;
	Moving<bool> timer;
	unsigned int turncounter;
};