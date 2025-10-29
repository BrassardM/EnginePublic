#include "Flags.h"

Flags::Flags()
{
	for (int i = {}; i < NUMBER_OF_FLAGGROUPS; i++) {
		flags[i] = 0;
	}
}

Flags::~Flags()
{
}

bool Flags::getFlag(int flag)
{
	return (flags[flag/NUMBER_OF_FLAGS]) & ((static_cast<FlagCollection>(1) << (flag % (8*sizeof(uint64_t)))));
}

void Flags::setFlag(int flag)
{
	flags[flag / NUMBER_OF_FLAGS] |= (static_cast< FlagCollection>(1) << (flag % (8 * sizeof(uint64_t))));
}

void Flags::resetFlag(int flag)
{
	flags[flag / NUMBER_OF_FLAGS] &= ~(static_cast<FlagCollection>(1) << (flag % (8 * sizeof(uint64_t))));
}

FlagCollection* Flags::getAllFlags()
{
	return flags;
}

void Flags::setAllFlags(FlagCollection* set)
{
	for (int i{}; i < NUMBER_OF_FLAGGROUPS; i++) {
		flags[i] = set[i];
	}
}
