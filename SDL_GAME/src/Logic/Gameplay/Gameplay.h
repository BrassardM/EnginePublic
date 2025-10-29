#include "../Inputbuffer/Inputbuffer.h"
#include "../SceneHandler/SceneHandler.h"
#include "../Graphic/RenderQueue/RenderQueue.h"
#include "../Audio/AudioQueue/AudioQueue.h"

#include "../../Graphic/Handlers/TextureHandler/TextureHandler.h"
#include "../../Graphic/Handlers/ModelHandler/ModelHandler.h"
#include "../../Graphic/Handlers/FontHandler/FontHandler.h"
#include "../../Graphic/Handlers/ShaderHandler/ShaderHandler.h"
#include "..\..\Audio\ABHandler\ABHandler.h"
#include "../GTextHandler/GTextHandler.h"
#include "../LevelHandler/LevelHandler.h"

#pragma once
class Gameplay {
public:
	Gameplay(TextureHandler& tHand, ModelHandler& mHand, FontHandler& fHand, ABHandler& abHand, GTextHandler& gtHand, LevelHandler& lHand, ShaderHandler& sHand);
	~Gameplay();
	
	void createScenes();

	void play(bool* addInput, RenderQueue*& outRenderQueue, AudioQueue*& outAudioQueue);

private:
	Inputbuffer inputbuffer;
	SceneHandler scenehandler;
};