#include "../../DirectionalEntity/DirectionalEntity.h"
#pragma once
class TalkingDirectionNPC : public DirectionalEntity {
public:
	TalkingDirectionNPC(EntityID eid, OpenGLBases::Texture* tex, int x, int y, int z, Player* player, const std::vector<GText*>& gt, GameTextBox* gtb, OpenGLBases::Texture* shadow, OpenGLBases::Model* shadowmod);
	~TalkingDirectionNPC() override;

	bool interact(Level* lvl) override;

	void reset(Level* lvl) override;
private:
	std::vector<GText*> text;
	bool first;

	Player* pl;

	GameTextBox* gtx;
};