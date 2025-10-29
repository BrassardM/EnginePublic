#include "Gameplay.h"

Gameplay::Gameplay(TextureHandler& tHand, ModelHandler& mHand, FontHandler& fHand, ABHandler& abHand, GTextHandler& gtHand, LevelHandler& lHand, ShaderHandler& sHand) : scenehandler(tHand,mHand,fHand,abHand, gtHand, lHand, sHand)
{
}

Gameplay::~Gameplay()
{
}

void Gameplay::createScenes()
{
	scenehandler.createScenes();
}

void Gameplay::play(bool* addInput, RenderQueue*& outRenderQueue, AudioQueue*& outAudioQueue)
{
	inputbuffer.newinput(addInput);
	scenehandler.play(*inputbuffer);


	//set queues
	outRenderQueue = scenehandler.getSceneRender();
	outAudioQueue = scenehandler.getSceneAudio();
}
