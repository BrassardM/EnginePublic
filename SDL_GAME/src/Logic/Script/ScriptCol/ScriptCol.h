#include "../Script.h"
typedef unsigned short int ScriptID;
#pragma once
class ScriptCol {
public:
	ScriptCol(Flags& _flags, GameTextBox* _gtb = nullptr, Player* _player = nullptr, std::vector<ScriptableEntity*> _se = {}, Level* _level = nullptr, SceneTypes::GameMap* _gameMap = nullptr);
	~ScriptCol();

	Script* operator[](ScriptID index);

	void createScript(ScriptID id, std::vector<ScriptCommand> script);
	
private:
	Player* player;
	std::vector<ScriptableEntity*> scriptableEntities;
	Level* level;
	SceneTypes::GameMap* gameMap;
	GameTextBox* gtb;
	Flags& flags;

	std::unordered_map<ScriptID,Script*> scripts;
};