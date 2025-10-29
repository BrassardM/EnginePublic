#include "Script.h"

Script::Script(const std::vector<ScriptCommand>& _script, Flags& _flags, GameTextBox* _gtb, Player* _player, std::vector<ScriptableEntity*> _se, Level* _level, SceneTypes::GameMap* _gameMap) : script(_script), player(_player), level(_level), gtb(_gtb), waitTimer{ false,true,1,FunctionType::CONSTANT }, currentScriptIndex(0), flags(_flags), branchElseIndex(NO_ARG), branchElseEndIndex(NO_ARG), textStart{false}, randomValue{0}, inIf(false), gameMap(_gameMap)
{
	for (ScriptableEntity* s : _se) {
		scriptableEntities[s->getID()] = s;
	}
}

Script::~Script()
{
}

void Script::setMusicChange(AudioBuff* mc)
{
	musicChange = mc;
}

void Script::setSceneChange(const std::vector<int>& spc)
{
	sceneChange = spc;
}

void Script::setSpawnChange(const std::vector<glm::ivec3>& spw)
{
	spawnChange = spw;
}

void Script::setAddText(const std::vector<std::vector<GText*>>& tx)
{
	text = tx;
}

bool Script::trigger()
{

	if (currentScriptIndex == branchElseIndex && inIf) {
		if (branchElseEndIndex == NO_ARG) {
			return true;
		}
		currentScriptIndex = branchElseEndIndex;
		inIf = false;
	}

	if (currentScriptIndex >= script.size()) {
		return true;
	}

	ScriptCommand current = script[currentScriptIndex];

	switch (current.scriptFunc) {
	case ScriptFuncs::IF:
	{
		branchElseIndex = current.arg[0];
		branchElseEndIndex = current.arg[1];

		bool flg = false;
		for (ScriptArgument fl : current.xarg) {
			flg = flg || flags.getFlag(fl);
		}

		if (flg){
			inIf = true;
			currentScriptIndex++;
		}
		else {
			if (branchElseIndex == NO_ARG) {
				return true;
			}
			else {
				currentScriptIndex = branchElseIndex;
			}
		}
		return trigger();
	}
		break;
	case ScriptFuncs::WAIT:
	{
		if (!waitTimer.hasStarted()) {
			waitTimer.changeLength(current.arg[0]);
			waitTimer.play();
		}
		if (*waitTimer) {
			waitTimer.stop();
			currentScriptIndex++;
			return trigger();
		}
		else {
			return false;
		}
	}
		break;
	case ScriptFuncs::GENRAND:
	{
		Random a{static_cast<unsigned int>(current.arg[0] - (current.arg[1]+1))};

		randomValue = *a + current.arg[1] + 1;
		
		currentScriptIndex++;

		return trigger();
	}
		break;
	case ScriptFuncs::TEXT:
	{
		if (!textStart) {
			textStart = true;
			if (current.arg[0] == USE_RAND) {
				gtb->activate(text[randomValue]);
			}
			else {
				gtb->activate(text[current.arg[0]]);
			}
		}
		if (gtb->getActivated()) {
			return false;
		}
		else {
			textStart = false;
			currentScriptIndex++;

			return trigger();
		}
	}
		break;
	case ScriptFuncs::WRITEFLAG:
	{
		flags.setFlag(current.arg[0]);
		currentScriptIndex++;
		return trigger();
	}
		break;
	case ScriptFuncs::RESETFLAG:
	{
		flags.resetFlag(current.arg[0]);
		currentScriptIndex++;
		return trigger();
	}
		break;
	}
	return true;
}

void Script::reset()
{
	waitTimer.stop();
	currentScriptIndex = 0;
	branchElseIndex = NO_ARG;
	branchElseEndIndex = NO_ARG;
	randomValue = 0;
	inIf = false;
}
