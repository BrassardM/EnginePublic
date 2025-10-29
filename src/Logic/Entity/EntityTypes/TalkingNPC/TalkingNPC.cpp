#include "TalkingNPC.h"

TalkingNPC::TalkingNPC(EntityID eid, OpenGLBases::Texture* tex, int x, int y, int z, const std::vector<GText*>& gt, GameTextBox* gtb, OpenGLBases::Texture* shadow, OpenGLBases::Model* shadowmod) : StaticEntity{ eid,tex,x,y,z, shadow,shadowmod }, first{true}, text{gt}, gtx{gtb}
{

}

TalkingNPC::~TalkingNPC()
{
}

bool TalkingNPC::interact(Level* lvl)
{
	if (first) {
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

void TalkingNPC::reset(Level* lvl)
{
	first = true;
}
