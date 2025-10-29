#include "MenuButton.h"

MenuButton::MenuButton(const glm::vec2& _pos, OpenGLBases::Texture* _icon, const std::string& menuTitle, MenuScreen* ms) : title(menuTitle), menuScreen(ms)
{
	button = new Sprite(0,0,1.0f,-1.0f,buttonTex);
	button->enable();
	icon = new Sprite(0, 0, 1.0f, -1.0f, _icon);
	icon->enable();
	selection = new Sprite(0, 0, 1.0f, -1.0f, selectionTex);
	pwo = new ParentWorldObject(_pos.x, _pos.y, 0.0f, MENU_BUTTON_SCALE, MENU_BUTTON_SCALE, 1.0f, 0.0f, 0.0f, 0.0f, { button,icon,selection });
	pwo->enable();
}

MenuButton::~MenuButton()
{
	delete button;
	delete icon;
	delete selection;
	delete pwo;
	delete menuScreen;
}

void MenuButton::loadNextButtons(MenuButton* _leftbutton, MenuButton* _rightbutton, MenuButton* _upbutton, MenuButton* _downbutton)
{
	leftbutton = _leftbutton;
	rightbutton = _rightbutton;
	upbutton = _upbutton;
	downbutton = _downbutton;
}

ParentWorldObject* MenuButton::getButton()
{
	return pwo;
}

void MenuButton::select()
{
	selection->enable();
}

void MenuButton::deselect()
{
	selection->disable();
}

void MenuButton::attachTextures(OpenGLBases::Texture* _buttonTex, OpenGLBases::Texture* _selectionTex)
{
	buttonTex = _buttonTex;
	selectionTex = _selectionTex;
}

MenuScreen* MenuButton::getMenuScreen()
{
	return menuScreen;
}

std::string MenuButton::getTitle() const
{
	return title;
}

MenuButton* MenuButton::next(MenuButtonDir mbd)
{
	switch (mbd) {
	case MenuButtonDir::UP:
		if (upbutton == nullptr) {
			return this;
		}
		else {
			return upbutton;
		}
	case MenuButtonDir::DOWN:
		if (downbutton == nullptr) {
			return this;
		}
		else {
			return downbutton;
		}
	case MenuButtonDir::RIGHT:
		if (rightbutton == nullptr) {
			return this;
		}
		else {
			return rightbutton;
		}
	case MenuButtonDir::LEFT:
		if (leftbutton == nullptr) {
			return this;
		}
		else {
			return leftbutton;
		}
	default:
		return this;
	}
}
