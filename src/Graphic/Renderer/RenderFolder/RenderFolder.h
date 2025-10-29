#include "../WorldObjects/WorldObjects.h"
#include "../Constants.h"
#include <vector>
#pragma once

class RenderFolder : public WorldObjects {
public:
	RenderFolder(const std::vector<WorldObjects*> _objs = {});
	~RenderFolder();

	void draw(const GlobalView& globalView, const glm::mat4& ext = { 1.0f }) override;

	void load(const std::vector<WorldObjects*> _objs = {});
private:
	std::vector<WorldObjects*> objs;
};