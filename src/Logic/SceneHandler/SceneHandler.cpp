#include "SceneHandler.h"
#include "../Files/FlagFile/FlagFile.h"
SceneHandler::SceneHandler(TextureHandler& _tHand, ModelHandler& _mHand, FontHandler& _fHand, ABHandler& _abHand, GTextHandler& _gtHand, LevelHandler& _lHand, ShaderHandler& _sHand) : sc(_tHand,_mHand,_fHand,_abHand, _gtHand,_lHand, _sHand, flags)
{
	{
		FlagFile sf;
		flags.setAllFlags(sf.getFlags());
	}
}

SceneHandler::~SceneHandler()
{

}

AudioQueue* SceneHandler::getSceneAudio()
{
	return currentScene->getAudioQueue();
}

RenderQueue* SceneHandler::getSceneRender()
{
	return currentScene->getRenderQueue();
}

void SceneHandler::createScenes()
{
	sc.createScenes();
	currentScene = sc.start();
	currentScene->beginScene();
}


void SceneHandler::play(bool* inputs)
{
	if (currentScene->getChange()) {
		currentScene->endScene();
		currentScene = currentScene->nextScene();
		currentScene->beginScene();
	}
	currentScene->play(inputs);
}