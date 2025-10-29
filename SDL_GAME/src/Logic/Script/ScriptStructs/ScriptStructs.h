#include "../Constants.h"
#pragma once
#define NO_ARG -1
#define USE_RAND -2

typedef int ScriptArgument;
typedef short int ScriptXArgument;

enum class ScriptFuncs {
	IF = 0, /*
	arg[0] : branch else index
	arg[1] : branch else end index
	arg[2] : not < 0

	xarg : flags
	*/
	WAIT = 1,/*
	arg[0] : Wait Timer
	*/
	GENRAND = 2, /*
	(MAX,MIN) not included

	arg[0] : Max value
	arg[1] : Min Value
	*/ 
	TEXT = 3, /*
	arg[0] : Text index
	*/
	WRITEFLAG = 4, /*
	arg[0] = Flag index
	*/
	RESETFLAG = 5, /*
	arg[0] = Flag index
	*/
};

struct ScriptCommand {
	ScriptFuncs scriptFunc;
	ScriptArgument arg[3] = { NO_ARG , NO_ARG , NO_ARG };
	std::vector<ScriptXArgument> xarg;

};
