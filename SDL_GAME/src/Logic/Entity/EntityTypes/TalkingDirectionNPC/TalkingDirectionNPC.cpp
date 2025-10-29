#include "TalkingDirectionNPC.h"

TalkingDirectionNPC::TalkingDirectionNPC(EntityID eid, OpenGLBases::Texture* tex, int x, int y, int z, Player* player, const std::vector<GText*>& gt, GameTextBox* gtb, OpenGLBases::Texture* shadow, OpenGLBases::Model* shadowmod) : DirectionalEntity{ eid,tex,x,y,z, shadow, shadowmod}, text(gt), gtx(gtb), first{true}, pl(player)
{
}

TalkingDirectionNPC::~TalkingDirectionNPC()
{
}

bool TalkingDirectionNPC::interact(Level* lvl)
{
	if (first) {
		sprite->changeFrame(dl.inverseFrame(pl->getPD()));
		first = false;
		gtx->activate(text);
	}

	if (gtx->getActivated()) {
		return false;
	}
	else {
		return true;
	}
}

void TalkingDirectionNPC::reset(Level* lvl)
{
	first = true;
}
