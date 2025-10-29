#include "..\..\Constants.h"
#include "Scene\Scene.h"
#include "../../Graphic/Handlers/TextureHandler/TextureHandler.h"
#include "../../Graphic/Handlers/ModelHandler/ModelHandler.h"
#include "../../Graphic/Handlers/FontHandler/FontHandler.h"
#include "../../Graphic/Handlers/ShaderHandler/ShaderHandler.h"
#include "..\..\Audio\ABHandler\ABHandler.h"
#include "../GTextHandler/GTextHandler.h"
#include "../LevelHandler/LevelHandler.h"

#include "../Graphic/RenderQueue/RenderQueue.h"
#include "../Audio/AudioQueue/AudioQueue.h"
#include "SceneCreator/SceneCreator.h"

#pragma once

class SceneHandler {
public:
	SceneHandler(TextureHandler& _tHand, ModelHandler& _mHand, FontHandler& _fHand, ABHandler& _abHand, GTextHandler& _gtHand, LevelHandler& lHand, ShaderHandler& sHand); //create all the scenes
	~SceneHandler();

	AudioQueue* getSceneAudio();
	RenderQueue* getSceneRender();
	
	void createScenes();

	void play(bool* inputs);
private:
	Flags flags;

	SceneCreator sc;
	Scene* currentScene;
};