#include "../SceneHandler/Scene/Scene.h"
#include "../GTextHandler/GTextStructs/GTextStructs.h"
#pragma once

class GameTextBox {
public:
	GameTextBox(AudioBuff* conf, OpenGLBases::Texture* textures, OpenGLBases::Font* font);
	~GameTextBox();

	void update(const bool& gonext, const bool& accelerateText);
	
	void changeDoot(Sound* sound, AudioQueue* aq);

	void attachToScene(RenderQueue* rq, AudioQueue* aq);

	void activate(const std::vector<GText*>& text);

	bool getActivated() const;

private:
	Sprite* box;
	Text* textrender;
	Sound* doot;
	Sound* confirm;
	std::vector<GText*> gtext;
	GText current;

	unsigned int currentLetterIndex;
	unsigned int currentTextIndex;

	bool finished;
	
	bool nextline;

	bool activated;

	void disable();


	Moving<bool> nextText;
	Moving<bool> delay;
};