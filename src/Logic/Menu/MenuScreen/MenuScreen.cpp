#include "MenuScreen.h"

MenuScreen::MenuScreen(OpenGLBases::Texture* menuTex)
{
	menuOverlay = new Overlay(menuTex,-1.0f,1.0f);
}

MenuScreen::~MenuScreen()
{
	delete menuOverlay;
}

void MenuScreen::attachMenu(RenderQueue* rq)
{
	rq->push2d(menuOverlay);
}

void MenuScreen::activateBackground()
{
	menuOverlay->enable();
}

void MenuScreen::deactivateBackground()
{
	menuOverlay->disable();
}
