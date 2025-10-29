#include "../../StaticEntity/StaticEntity.h"
#include "../../../GTextHandler/GTextStructs/GTextStructs.h"
#pragma once
class TalkingNPC : public StaticEntity {
public:
	TalkingNPC(EntityID eid, OpenGLBases::Texture* tex, int x, int y, int z, const std::vector<GText*>& gt, GameTextBox* gtb, OpenGLBases::Texture* shadow, OpenGLBases::Model* shadowmod);
	~TalkingNPC() override;

	bool interact(Level* lvl) override;

	void reset(Level* lvl) override;
private:
	std::vector<GText*> text;
	bool first;
	
	GameTextBox* gtx;
};