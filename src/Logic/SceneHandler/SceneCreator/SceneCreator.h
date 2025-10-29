#pragma once
#include "../../../Graphic/Handlers/TextureHandler/TextureHandler.h"
#include "../../../Graphic/Handlers/ModelHandler/ModelHandler.h"
#include "../../../Graphic/Handlers/FontHandler/FontHandler.h"
#include "..\..\..\Audio\ABHandler\ABHandler.h"
#include "..\..\GTextHandler\GTextHandler.h"
#include "..\..\LevelHandler\LevelHandler.h"
#include "../../../Graphic/Handlers/ShaderHandler/ShaderHandler.h"
#include "../Scene/Scene.h"
#include "../SceneTypes/GameMap/GameMap.h"
#include "../../GameTextBox/GameTextBox.h"

#include "../../LevelEvents/LevelEvent/LevelEventTypes/Teleporter/Teleporter.h"
#include "../../Entity/EntityTypes/TalkingNPC/TalkingNPC.h"
#include "../../Entity/EntityTypes/ScriptNPC/ScriptNPC.h"
#include "../../Entity/EntityTypes/TalkingDirectionNPC/TalkingDirectionNPC.h"
#include "../../Flags/Flags.h"
#include "../../Script/GlobalScriptCol/GlobalScriptCol.h"
#include "../../Menu/Menu.h"

class SceneCreator {
public:
	SceneCreator(TextureHandler& _tHand, ModelHandler& _mHand, FontHandler& _fHand, ABHandler& _abHand, GTextHandler& _gtHand, LevelHandler& _lHand, ShaderHandler& _sHand, Flags& _flags);
	~SceneCreator();

	void createScenes();
	
	Scene* start();

private:
	TextureHandler& tHand;
	ModelHandler& mHand;
	FontHandler& fHand;
	ABHandler& abHand;
	GTextHandler& gtHand;
	LevelHandler& lHand;
	ShaderHandler& sHand;

	Flags& flags;

	Menu* menu;

	Tileset* ts;
	TilesetAnimated* ta;

	GameTextBox* gtb;

	LevelEvents les;
	EntityGrouping egs;

	GlobalScriptCol gsc;

	std::vector<Scene*> scenes;
};