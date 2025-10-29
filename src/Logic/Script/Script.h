#include "../SceneHandler/SceneTypes/GameMap/GameMap.h"
#include "../Entity/ScriptableEntity/ScriptableEntity.h"
#include "../Flags/Flags.h"
#include "ScriptStructs/ScriptStructs.h"
#pragma once

class Script {
public:
	Script(const std::vector<ScriptCommand>& _script, Flags& _flags, GameTextBox* _gtb = nullptr, Player* _player = nullptr, std::vector<ScriptableEntity*> _se = {}, Level* _level = nullptr, SceneTypes::GameMap* _gameMap = nullptr);
	~Script();

	void setMusicChange(AudioBuff* mc);


	void setSceneChange(const std::vector<int>& spc);
	void setSpawnChange(const std::vector<glm::ivec3>& spw);

	void setAddText(const std::vector<std::vector<GText*>>& tx);

	bool trigger();

	void reset();

private:
//things the script will change
	Player* player;
	std::unordered_map<EntityID,ScriptableEntity*> scriptableEntities;
	Level* level;
	SceneTypes::GameMap* gameMap;
	GameTextBox* gtb;

//things the script will use to change
	Flags& flags;

	AudioBuff* musicChange;
	std::vector<int> sceneChange;
	std::vector<glm::ivec3> spawnChange;
	std::vector<std::vector<GText*>> text;

	Moving<bool> waitTimer;

	bool textStart;

	bool inIf;

	int branchElseIndex;
	int branchElseEndIndex;

	int randomValue;

//script
	std::vector<ScriptCommand> script;
	unsigned int currentScriptIndex;
};