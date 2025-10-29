#include "../Constants.h"
#include <cstdint>
#pragma once
typedef uint64_t FlagCollection;

class Flags {
public:
	Flags();
	~Flags();

	bool getFlag(int flag);
	void setFlag(int flag);
	void resetFlag(int flag);

	FlagCollection* getAllFlags();
	void setAllFlags(FlagCollection* set);
private:
	FlagCollection flags[NUMBER_OF_FLAGGROUPS];
};