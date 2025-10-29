#include "Scene.h"

Scene::Scene() : sceneChange({}), changeScene(false), sceneChangeIndex(0)
{
}

void Scene::attachScenesChange(std::vector<Scene*> change)
{
	sceneChange = change;
}

Scene* Scene::nextScene() const
{
	return sceneChange[sceneChangeIndex];
}

bool Scene::getChange() const
{
	return changeScene;
}

int Scene::specificChange(Scene* next)
{
	int size = sceneChange.size();
	sceneChange.push_back(next);
	return size;
}

RenderQueue* Scene::getRenderQueue()
{
	return renderQueue;
}

AudioQueue* Scene::getAudioQueue()
{
	return audioQueue;
}

void Scene::requestChangeScene(int index)
{
	sceneChangeIndex = index;
	changeScene = true;
}

void Scene::initChange()
{
	sceneChangeIndex = 0;
	changeScene = false;
}
