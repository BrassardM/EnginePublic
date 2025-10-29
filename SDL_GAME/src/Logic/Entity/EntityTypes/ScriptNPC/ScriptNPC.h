#include "../../DirectionalEntity/DirectionalEntity.h"
#include "../../../Script/Script.h"
#pragma once
class ScriptNPC : public DirectionalEntity {
public:
	ScriptNPC(EntityID eid, OpenGLBases::Texture* tex, int x, int y, int z, Script* script, Player* pl, OpenGLBases::Texture* shadow, OpenGLBases::Model* shadowmod, bool walkInteractable, bool selectInteractable);
	~ScriptNPC() override;

	bool interact(Level* lvl) override;

	void reset(Level* lvl) override;
private:
	std::vector<GText*> text;
	bool first;

	Player* player;

	Script* sc;
};