#pragma once
#include "../../Scene/Scene.h"
#include "../../../Level/Level.h"
#include "../../../Player/Player.h"
#include "../Logic/LevelHandler/LevelHandler.h"
#include "../../../Entity/EntityGrouping/EntityGrouping.h"
#include "../Logic/GameTextBox/GameTextBox.h"
#include "../../../Menu/Menu.h"
namespace SceneTypes {
	class GameMap : public Scene {
	public:
		GameMap(Menu* _menu, glm::ivec3 sspos,AudioBuff * musicBuff, Tileset* tileset, TilesetAnimated* tilesetAnimated, Level* lvl, OpenGLBases::Texture* bgtex, OpenGLBases::Texture* playerTex, AudioBuff* buzz, LevelEvents& les, EntityGrouping& egs, GameTextBox* gts, OpenGLBases::Texture* shadow, OpenGLBases::Model* shadowmod, float pcameraDistX = 5.0f, float pcameraDistZ = -5.0f, bool enablefog = false, float fogStart = 1.0f, float fogEnd = 0.0f, glm::vec3 color = { 0.0f,0.0f,0.0f }, OpenGLBases::Shader* renderFilter = nullptr);
		~GameMap();
		void beginScene() override;
		void endScene() override;

		void play(bool* inputs) override;

		Player* getPlayer();

		void changeMusic(AudioBuff* musicBuff, unsigned int fadeTime = MUSICFADE);

		void stopMusic();

		void playMusic();

		void switchSpawnPos(const glm::ivec3& s);

		void enableUpdate();
		void disableUpdate();
	private:
		Tileset* ts;
		TilesetAnimated* ta;
		Level* level;
		Player pl;
		LevelEvents& le;
		EntityGrouping& eg;
		GameTextBox* gt;

		Sound* music;
		Sound* musicSwitch;
		Moving<float> musicChange;

		float cameraDistX;
		float cameraDistZ;

		glm::vec3 camerapos;
		glm::vec3 cameraori;

		bool musicChanging;

		void checkMusicChange();

		glm::ivec3 spawnpos;

		bool updateEnable;
		bool globalupdates;

		RenderFolder* renderOverlay;

		Menu* menu;
	};	
}