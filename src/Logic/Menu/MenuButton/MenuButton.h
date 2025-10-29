#include "../../SceneHandler/Scene/Scene.h"
#include "../MenuScreen/MenuScreen.h"
#include "../Constants.h"
#pragma once
enum class MenuButtonDir {
	UP,
	DOWN,
	LEFT,
	RIGHT,
	NO_DIR
};

class MenuButton {
public:
	MenuButton(const glm::vec2& _pos, OpenGLBases::Texture* _icon, const std::string& menuTitle, MenuScreen* ms );
	~MenuButton();
	
	void loadNextButtons(MenuButton* _leftbutton,MenuButton* _rightbutton, MenuButton* _upbutton, MenuButton* _downbutton);
	
	ParentWorldObject* getButton();
	void select();
	void deselect();

	static void attachTextures(OpenGLBases::Texture* _buttonTex, OpenGLBases::Texture* _selectionTex);

	MenuScreen* getMenuScreen();

	std::string getTitle() const;

	MenuButton* next(MenuButtonDir mbd);
private:
	std::string title;
	bool selected;
	MenuScreen* menuScreen;
	MenuButton* leftbutton;
	MenuButton* rightbutton;
	MenuButton* upbutton;
	MenuButton* downbutton;
	Sprite* button;
	inline static OpenGLBases::Texture* buttonTex = nullptr;
	inline static OpenGLBases::Texture* selectionTex = nullptr;
	Sprite* icon;
	Sprite* selection;
	ParentWorldObject* pwo;
};