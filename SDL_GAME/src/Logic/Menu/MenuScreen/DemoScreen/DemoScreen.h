#include "../MenuScreen.h"
#pragma once
class DemoScreen : public MenuScreen {
public: 
	DemoScreen(OpenGLBases::Texture* texture) : MenuScreen(texture) {}
	~DemoScreen() override {}
	void attatchToRenderQueue(RenderQueue* rq, AudioQueue* aq) override {
		attachMenu(rq);
	}
	bool update(bool left, bool right, bool up, bool down, bool select, bool back) override {
		if (back) {
			return BACK;
		}
		else {
			return ACTIVE;
		}
	}
	void activate() override {
		activateBackground();
	}
	void deactivate() override {
		deactivateBackground();
	}
};