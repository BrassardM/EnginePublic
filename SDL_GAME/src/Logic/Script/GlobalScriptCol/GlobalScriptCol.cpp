#include "GlobalScriptCol.h"

GlobalScriptCol::GlobalScriptCol()
{
}

GlobalScriptCol::~GlobalScriptCol()
{
	for (std::pair<ScriptColID, ScriptCol*> sc : scriptCols ) {
		delete sc.second;
	}
}

void GlobalScriptCol::createScriptCol(ScriptColID id, Flags& _flags, GameTextBox* _gtb, Player* _player, std::vector<ScriptableEntity*> _se, Level* _level, SceneTypes::GameMap* _gameMap)
{
	scriptCols[id] = new ScriptCol{_flags,_gtb,_player,_se,_level,_gameMap};
}

ScriptCol* GlobalScriptCol::operator[](ScriptColID id)
{
	return scriptCols[id];
}

Script* GlobalScriptCol::getScript(ScriptColID scid, ScriptID sid)
{
	return scriptCols[scid]->operator[](sid);
}
