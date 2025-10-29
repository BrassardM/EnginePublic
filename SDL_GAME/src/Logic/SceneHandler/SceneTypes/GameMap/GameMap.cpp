#include "GameMap.h"

SceneTypes::GameMap::GameMap(Menu* _menu, glm::ivec3 sspos, AudioBuff* musicBuff, Tileset* tileset, TilesetAnimated* tilesetAnimated, Level* lvl, OpenGLBases::Texture* bgtex, OpenGLBases::Texture* playerTex, AudioBuff* buzz, LevelEvents& les, EntityGrouping& egs, GameTextBox* gts, OpenGLBases::Texture* shadow, OpenGLBases::Model* shadowmod, float pcameraDistX, float pcameraDistZ, bool enablefog, float fogStart, float fogEnd, glm::vec3 color, OpenGLBases::Shader* renderFilter) : ts(tileset), level(lvl), pl(playerTex, 0, 0, 0, buzz, shadow, shadowmod), le(les), eg(egs), menu(_menu),
gt{ gts }, musicChange{ 0.0f,INGAME_MUSIC_VOL, MUSICFADE, FunctionType::LINEAR }, musicChanging{ false }, music{nullptr}, musicSwitch{nullptr}, spawnpos { sspos }, updateEnable(true), cameraDistX(pcameraDistX), cameraDistZ(pcameraDistZ), ta(tilesetAnimated), globalupdates(true)
{
	renderQueue = new RenderQueue(bgtex, {}, {}, { 0.0f, 5.0f, 0.0f }, { 0.0f,-1.0f,1.0f }, {}, {}, {}, enablefog, fogStart, fogEnd, color, renderFilter);
	audioQueue = new AudioQueue();

	music = new Sound(musicBuff, INGAME_MUSIC_VOL, true);
	music->play();

	audioQueue->setSound(1, music);

	renderOverlay = new RenderFolder();
	renderOverlay->enable();

	renderQueue->push2d(renderOverlay);
}

SceneTypes::GameMap::~GameMap()
{
	delete renderOverlay;
	delete renderQueue;
	delete audioQueue;
	delete music;
	if (musicSwitch != nullptr) {
		delete musicSwitch;
	}
}

void SceneTypes::GameMap::beginScene()
{
	level->loadLevel(renderQueue, ts, ta);
	pl.giveToScene(renderQueue, audioQueue);

	for (EntityID eid : level->getEntities()) {
		Entity* entity = eg.getEntity(eid);
		entity->attachToScene(renderQueue, audioQueue);
		entity->initEntity(level);
		level->loadToRFLs(entity->getObject());
	}
	level->loadToRFLs(pl.getAB());

	gt->attachToScene(renderQueue, audioQueue);

	pl.changePos(spawnpos, level);

	//always attach menu last
	menu->attach(renderQueue, audioQueue);
}

void SceneTypes::GameMap::endScene()
{
	ts->clearPos();
}

void SceneTypes::GameMap::play(bool* inputs)
{
	if (!gt->getActivated()) {
		globalupdates = menu->update(inputs[LEFTK], inputs[RIGHTK], inputs[UPK], inputs[DOWNK], inputs[ZK], inputs[XK], inputs[SK]);
	}
	if (globalupdates) {
		pl.checkEvent(le, level);
		pl.checkInteract(inputs[ZK], { inputs[UPK], inputs[DOWNK], inputs[RIGHTK], inputs[LEFTK] }, level, eg);

		if (updateEnable) {
			pl.update({ inputs[UPK], inputs[DOWNK], inputs[RIGHTK], inputs[LEFTK] }, level);

			for (EntityID eid : level->getEntities()) {
				eg.getEntity(eid)->update(level);
			}
		}
		gt->update(inputs[ZK], inputs[XK]);

		pl.getCameraPos(camerapos, cameraori, cameraDistX, cameraDistZ);


		renderQueue->changeCameraPos(camerapos);
		renderQueue->changeCameraOrientation(cameraori);

		ta->update();
	}

	checkMusicChange();
}

Player* SceneTypes::GameMap::getPlayer()
{
	return &pl;
}

void SceneTypes::GameMap::changeMusic(AudioBuff* musicBuff, unsigned int fadeTime)
{
	if (musicChanging) {
		return;
	}
	musicSwitch = new Sound(musicBuff, 0.0f, true);
	musicChanging = true;
	musicChange.changeLength(fadeTime);
	musicChange.play();
	musicSwitch->play();
	audioQueue->setSound(0,musicSwitch);
}
void SceneTypes::GameMap::stopMusic()
{
	if (musicChanging) {
		return;
	}
	music->endSound();
}

void SceneTypes::GameMap::playMusic()
{
	if (musicChanging) {
		return;
	}
	music->play();
}

void SceneTypes::GameMap::switchSpawnPos(const glm::ivec3& s)
{
	spawnpos = s;
}

void SceneTypes::GameMap::enableUpdate()
{
	updateEnable = true;
}

void SceneTypes::GameMap::disableUpdate()
{
	updateEnable = false;
}

void SceneTypes::GameMap::checkMusicChange()
{
	if (musicChanging) {
		float newVol = *musicChange;
		music->changeVol(INGAME_MUSIC_VOL - newVol);
		musicSwitch->changeVol(newVol);
		if (musicChange.hasEnded()) {
			musicChanging = false;
			delete music;
			music = musicSwitch;
			audioQueue->setSound(1, music);
			musicSwitch = nullptr;
			audioQueue->rmSound(0);
		}
	}
}
