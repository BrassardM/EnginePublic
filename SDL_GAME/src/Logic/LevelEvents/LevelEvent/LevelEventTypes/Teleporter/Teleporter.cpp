#include "Teleporter.h"

Teleporter::Teleporter(LevelEventID lid, bool reusable, Level* lvl, Player* pl, glm::ivec3 t) : LevelEvent(lid, reusable), level(lvl), player(pl), target(t), state(0), timer(false,true,30,FunctionType::CONSTANT), turncounter(0), first(true)
{
}

Teleporter::~Teleporter()
{
}

bool Teleporter::execute()
{
	if (first) {
		first = false;
		timer.play();
		player->resetMovement(level);
	}
	if (*timer) {
		if (turncounter > 3) {
			turncounter %= 4;
		}
		switch (turncounter) {
		case(0):
			player->changeStandingDirection(level, PlayerDir::down);
			break;
		case(1):
			player->changeStandingDirection(level, PlayerDir::left);
			break;
		case(2):
			player->changeStandingDirection(level, PlayerDir::up);
			break;
		case(3):
			player->changeStandingDirection(level, PlayerDir::right);
			break;
		}
		turncounter++;
		if (turncounter >= 4) {
			state++;
		}
		timer.stop();
		if (state <= 4) {
			timer.changeLength(30 - 7 * state);
		}
		timer.play();
		if (state >= 6) {
			player->changeStandingDirection(level, PlayerDir::down);
			player->changePos(target, level);
			return true;
		}
	}
	return false;
}

void Teleporter::reset()
{
	first = true;
	timer.stop();
	timer.changeLength(30);
	state = 0;
	turncounter = 0;
}
