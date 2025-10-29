#include "NoDepthObject.h"

NoDepthObject::NoDepthObject(WorldObjects* wo) : _wo(wo)
{
}

void NoDepthObject::draw(const GlobalView& gv, const glm::mat4& ext)
{
	glDisable(GL_DEPTH_TEST);
	glDepthMask(GL_FALSE);

	_wo->draw(gv,ext);

	glEnable(GL_DEPTH_TEST);
	glDepthMask(GL_TRUE);
}
