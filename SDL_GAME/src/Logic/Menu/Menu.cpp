#include "Menu.h"
#include "../Constants.h"

Menu::Menu(std::vector<MenuButton*> _buttons, OpenGLBases::Texture* _popupBacksprite, OpenGLBases::Font* textFont, AudioBuff* select, AudioBuff* switchab) : buttons(_buttons), scaleUp(0.0f,MENU_SCALE,MENU_SCALEUP_TIME,FunctionType::EASEOUT), state(MenuState::NO_ACTIVE), activeButton(buttons[0]), delay(false,true, MENU_SWITCH_DELAY_TIME,FunctionType::CONSTANT), menuOpenDelay(false, true, MENU_OPEN_DELAY_TIME, FunctionType::CONSTANT)
{
	selectSound = new Sound(select, MENU_SELECT_VOLUME);
	switchSound = new Sound(switchab, MENU_SWITCH_VOLUME);
	activeButton->select();
	popupBacksprite = new Sprite(0.0f, 0.0f, 1.0f, -1.0f, _popupBacksprite);
	popupBacksprite->enable();
	topText = new Text(textFont, activeButton->getTitle(), MENUTEXTOFFSETX, MENUTEXTOFFSETY, MENUTEXTSCALE, MENUTEXTCOLOR,MENUTEXTDROPDIST, MENUTEXTDROPCOL);
	topText->enable();
	menu = new ParentWorldObject(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, {popupBacksprite,topText});
	for (MenuButton* button : buttons) {
		menu->addChild(button->getButton());
	}
}

Menu::~Menu()
{
	delete popupBacksprite;
	delete topText;
	delete menu;
	for (MenuButton* button : buttons) {
		delete button;
	}
	delete selectSound;
	delete switchSound;
}

bool Menu::update(bool left, bool right, bool up, bool down, bool select, bool back, bool menubutton)
{
	bool mod;
	float scale;
	bool changeButtonCheck;
	switch (state) {
	case (MenuState::NO_ACTIVE):
		mod = *menuOpenDelay || !menuOpenDelay.hasStarted();
		if (menuOpenDelay.hasEnded()) {
			menuOpenDelay.stop();
		}
		if (menubutton && mod) {
			switchSound->play();
			state = MenuState::IN_ANIM_OPEN;
			menu->enable();
			scaleUp.play();
			return update(left, right, up, down, select, back, menubutton);
		}
		else {
			return CANMOVE;
		}
	case (MenuState::IN_ANIM_OPEN):
		scale = *scaleUp;
		menu->updateScale(scale,scale,1.0f);
		if (scaleUp.hasEnded()) {
			state = MenuState::BUTTON_ACTIVE;
			scaleUp.stop();
			return update(left, right, up, down, select, back, menubutton);
		}
		return CANNOTMOVE;
	case (MenuState::BUTTON_ACTIVE):
		if (back || menubutton) {
			menuOpenDelay.play();
			menu->disable();
			menu->updateScale(0.0f, 0.0f, 1.0f);
			state = MenuState::NO_ACTIVE;
			delay.stop();
			return CANMOVE;
		}

		if (select) {
			selectSound->play();
			menu->disable();
			menu->updateScale(0.0f, 0.0f, 1.0f);
			delay.stop();
			state = MenuState::SCREEN_ACTIVE;
			currentScreen = activeButton->getMenuScreen();
			currentScreen->activate();
			return update(left, up, right, down, select, back, menubutton);
		}

		changeButtonCheck = !delay.hasStarted() || *delay;
		if (delay.hasEnded()) {
			delay.stop();
		}
		if (changeButtonCheck) {	
			MenuButtonDir dirLR = MenuButtonDir::NO_DIR;
			MenuButtonDir dirUD = MenuButtonDir::NO_DIR;
			if (left && !right) {
				switchSound->play();
				dirLR = MenuButtonDir::LEFT;
				delay.play();
			}
			else if (!left && right) {
				switchSound->play();
				dirLR = MenuButtonDir::RIGHT;
				delay.play();
			}
			if (down && !up) {
				switchSound->play();
				dirUD = MenuButtonDir::DOWN;
				delay.play();
			}
			else if (!down && up) {
				switchSound->play();
				dirUD = MenuButtonDir::UP;
				delay.play();
			}
			activeButton->deselect();
			activeButton = activeButton->next(dirLR);
			activeButton = activeButton->next(dirUD);
			activeButton->select();
			topText->changeText(activeButton->getTitle());
		}
		return CANNOTMOVE;
	case (MenuState::SCREEN_ACTIVE):
		if (currentScreen->update(left, right, up, down, select, back)) {
			return CANNOTMOVE;
		}
		else {
			switchSound->play();
			currentScreen->deactivate();
			state = MenuState::NO_ACTIVE;
			return CANMOVE;
		}
	}
}

void Menu::attach(RenderQueue* rq, AudioQueue* aq)
{
	aq->pushSound(selectSound);
	aq->pushSound(switchSound);
	rq->push2d(menu);
	for (MenuButton* button : buttons) {
		button->getMenuScreen()->attatchToRenderQueue(rq, aq);
	}
}
