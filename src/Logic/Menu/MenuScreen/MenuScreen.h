#include "../../SceneHandler/Scene/Scene.h"

#pragma once
#define ACTIVE true
#define BACK false
class MenuScreen {
public:
	MenuScreen(OpenGLBases::Texture* menuTex);
	virtual ~MenuScreen();
	virtual void attatchToRenderQueue(RenderQueue* rq, AudioQueue* aq) = 0;
	virtual bool update(bool left, bool right, bool up, bool down, bool select, bool back) = 0;
	virtual void activate() = 0;
	virtual void deactivate() = 0;
protected:
	void attachMenu(RenderQueue* rq);
	void activateBackground();
	void deactivateBackground();
private:
	Overlay* menuOverlay;
};