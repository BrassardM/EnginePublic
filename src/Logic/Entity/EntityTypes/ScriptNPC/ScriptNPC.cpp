#include "ScriptNPC.h"


ScriptNPC::ScriptNPC(EntityID eid, OpenGLBases::Texture* tex, int x, int y, int z, Script* script, Player* pl, OpenGLBases::Texture* shadow, OpenGLBases::Model* shadowmod, bool walkInteractable, bool selectInteractable) : DirectionalEntity{ eid,tex,x,y,z, shadow, shadowmod, walkInteractable,selectInteractable }, sc{ script }, first{ true }, player{pl}
{
}

ScriptNPC::~ScriptNPC()
{
}

bool ScriptNPC::interact(Level* lvl)
{
	if (first) {
		sprite->changeFrame(dl.inverseFrame(player->getPD()));
		first = false;
	}
	return sc->trigger();
}

void ScriptNPC::reset(Level* lvl)
{
	first = true;
	sc->reset();
}
