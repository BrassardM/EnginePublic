#include "../ScriptCol/ScriptCol.h"
typedef unsigned short int ScriptColID;
#pragma once
class GlobalScriptCol {
public:
	GlobalScriptCol();
	~GlobalScriptCol();

	void createScriptCol(ScriptColID id, Flags& _flags, GameTextBox* _gtb = nullptr, Player* _player = nullptr, std::vector<ScriptableEntity*> _se = {}, Level* _level = nullptr, SceneTypes::GameMap* _gameMap = nullptr);

	ScriptCol* operator[](ScriptColID id);

	Script* getScript(ScriptColID scid, ScriptID sid);
private:
	std::unordered_map<ScriptColID,ScriptCol*> scriptCols;
};