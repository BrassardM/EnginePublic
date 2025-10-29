#include "RenderQueue.h"
#include "GL/glew.h"

RenderQueue::RenderQueue(OpenGLBases::Texture* bgtex, std::vector<WorldObjects*> twoobjs, std::vector<WorldObjects*> twodepthobj, glm::vec3 pos, glm::vec3 ori, std::vector<WorldObjects*> thrdobjs, std::vector<WorldObjects*> prio, std::vector<WorldObjects*> lateobjs, bool fogEnabled, float fogStart, float fogEnd, glm::vec3 fogCol, OpenGLBases::Shader* fbshader) : backgroundtexture(bgtex), framebuffershader(fbshader), thrd(thrdobjs), twod(twoobjs), priority(prio), camera_position(pos), camera_orientation(ori), late(lateobjs), start(fogStart), end(fogEnd), fogDisabled(!fogEnabled), fogColor(fogCol), twodepth(twodepthobj)
{
}

RenderQueue::~RenderQueue()
{
}

void RenderQueue::draw(const GlobalView& globalview)
{
	for (WorldObjects* ob : priority) {
		ob->draw(globalview);
	}

	for (WorldObjects* ob : thrd) {
		ob->draw(globalview);
	}

	for (WorldObjects* ob : late) {
		ob->draw(globalview);
	}
	
	for (WorldObjects* ob : twodepth) {
		ob->draw(globalview);
	}

	glDisable(GL_DEPTH_TEST);
	for (WorldObjects* ob : twod) {
		ob->draw(globalview);
	}
	glEnable(GL_DEPTH_TEST);
}

void RenderQueue::priorityPush(WorldObjects* torender)
{
	priority.push_back(torender);
}

void RenderQueue::push3d(WorldObjects* torender)
{
	thrd.push_back(torender);
}

void RenderQueue::pushBulk(WorldObjects** objects, int nObjs)
{
	for (int i{}; i < nObjs; i++) {
		thrd.push_back(objects[i]);
	}
}

void RenderQueue::push2d(WorldObjects* torender)
{
	twod.push_back(torender);
}

void RenderQueue::push2dNoDepth(WorldObjects* torender)
{
	twodepth.push_back(torender);
}

void RenderQueue::latePush(WorldObjects* torender)
{
	late.push_back(torender);
}

void RenderQueue::changeCameraPos(glm::vec3 pos)
{
	camera_position = pos;
}

void RenderQueue::changeCameraOrientation(glm::vec3 ori)
{
	camera_orientation = ori;
}

OpenGLBases::Texture* RenderQueue::getbgtex() const
{
	return backgroundtexture;
}

OpenGLBases::Shader* RenderQueue::getfbshader() const
{
	return framebuffershader;
}

glm::vec3& RenderQueue::getCamPosition()
{
	return camera_position;
}

glm::vec3& RenderQueue::getCamOrientation()
{
	return camera_orientation;
}

glm::vec3& RenderQueue::getFogColor()
{
	return fogColor;
}

float RenderQueue::getFogStart()
{
	if (fogDisabled) {
		return 1.0f;
	}
	else {
		return start;
	}
}

float RenderQueue::getFogEnd()
{
	if (fogDisabled) {
		return 0.0f;
	}
	else {
		return end;
	}
}