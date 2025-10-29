#include "ScriptCol.h"

ScriptCol::ScriptCol(Flags& _flags, GameTextBox* _gtb, Player* _player, std::vector<ScriptableEntity*> _se, Level* _level, SceneTypes::GameMap* _gameMap) : player(_player), gtb(_gtb), flags(_flags), scriptableEntities{ _se }, gameMap(_gameMap)
{
}

ScriptCol::~ScriptCol()
{
	for (std::pair<ScriptID, Script*> s : scripts) {
		delete s.second;
	}
}

Script* ScriptCol::operator[](ScriptID index)
{
	return scripts[index];
}

void ScriptCol::createScript(ScriptID id, std::vector<ScriptCommand> script)
{
	scripts[id] = (new Script(script, flags, gtb, player, scriptableEntities, level, gameMap));
}
