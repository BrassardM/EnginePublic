#include "../SceneHandler/Scene/Scene.h"
#include "MenuButton/MenuButton.h"
#pragma once
class Menu {
public :
	Menu(std::vector<MenuButton*> _buttons, OpenGLBases::Texture* _popupBacksprite, OpenGLBases::Font* textFont, AudioBuff* select, AudioBuff* switchab);
	~Menu();

	bool update(bool left, bool right, bool up, bool down, bool select, bool back, bool menubutton);

	void attach(RenderQueue* rq, AudioQueue* aq);
private:
	ParentWorldObject* menu;
	Sprite* popupBacksprite;
	Text* topText;
	std::vector<MenuButton*> buttons;
	MenuButton* activeButton;
	MenuScreen* currentScreen;
	Moving<float> scaleUp;
	Moving<bool> delay;
	Moving<bool> menuOpenDelay;
	Sound* selectSound;
	Sound* switchSound;


	enum class MenuState {
		NO_ACTIVE,
		IN_ANIM_OPEN,
		BUTTON_ACTIVE,
		SCREEN_ACTIVE
	};
	MenuState state;
};