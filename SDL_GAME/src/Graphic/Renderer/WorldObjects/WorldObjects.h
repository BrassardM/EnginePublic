#include "../GlobalView/GlobalView.h"

#pragma once
class WorldObjects {
public:
	WorldObjects();
	virtual ~WorldObjects() = default;

	virtual void draw(const GlobalView& globalView, const glm::mat4& ext = {1.0f}) = 0;

	void enable();
	void disable();
protected:
	bool disabled;
};