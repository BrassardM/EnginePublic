#include "RenderFolder.h"

RenderFolder::RenderFolder(const std::vector<WorldObjects*> _objs) : objs{_objs}
{
}

RenderFolder::~RenderFolder()
{
}

void RenderFolder::draw(const GlobalView& globalView, const glm::mat4& ext)
{
	if (disabled) {
		return;
	}
	for (WorldObjects* wo : objs) {
		wo->draw(globalView, ext);
	}
}

void RenderFolder::load(const std::vector<WorldObjects*> _objs)
{
	objs = _objs;
}
