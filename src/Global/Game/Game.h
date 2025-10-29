#include <SDL3\SDL.h>
#include <string>
#include "../../Graphic/Handlers/TextureHandler/TextureHandler.h"
#include "../../Graphic/Handlers/ShaderHandler/ShaderHandler.h"
#include "../../Graphic/Handlers/ModelHandler/ModelHandler.h"
#include "../../Graphic/Handlers/FontHandler/FontHandler.h"
#include "..\..\Audio\ABHandler\ABHandler.h"
#include "..\..\Logic\GTextHandler\GTextHandler.h"
#include "..\..\Logic\LevelHandler\LevelHandler.h"

#include "..\..\Control\EventHandler\EventHandler.h"

#include "..\FrameRate\FrameRate.h"
#include "..\..\Logic\Gameplay\Gameplay.h"
#include "..\..\Graphic\Renderer\Renderer.h"
#include "..\..\Audio\AudioPlayer\AudioPlayer.h"
#include "../../Logic/Random/Random.h"

#define DEBUG
#include "..\..\Debug\OpenGLDebug\OpenGLDebug.h"

#pragma once
class Game {
public:
	Game();
	~Game();
	
	void run();
	
private:
	PART1 //debugging

	SDL_Window* window;
	std::string windowName;
	int windowWidth;
	int windowHeight;
	CentererGL cgl;
	
	SDL_GLContext context;
	Renderer* renderer;
	TextureHandler tHand;
	ShaderHandler sHand;
	ModelHandler mHand;
	FontHandler fHand;
	ABHandler abHand;
	GTextHandler gtHand;
	LevelHandler lHand;

	AudioPlayer* player;
	FrameRate frameRate;
	
	bool isRunning;
	EventHandler eventHandler;
	SDL_Event event;
	bool* instructions;

	RenderQueue* rqueue;
	AudioQueue* aqueue;

	Gameplay gameplay;
};