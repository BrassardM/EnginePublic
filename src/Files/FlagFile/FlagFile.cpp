#include "FlagFile.h"

FlagFile::FlagFile() : FileExtractor("flag.sav")
{
	std::string flagString = readRaw();

	if (flagString.size() != NUMBER_OF_FLAGGROUPS * 8) {
		saveEmpty();
		for (int i = {}; i < NUMBER_OF_FLAGGROUPS; i++) {
			flags[i] = 0;
		}
	}
	else {
		int currentFlagGroup = 0;
		uint64_t currentFlagList = 0;

		for (int i = {}; i < flagString.size(); i++) {
			currentFlagList |= (static_cast<uint64_t>(flagString[i] & 0xFF) << static_cast<uint64_t>(8*(7 - (i % 8))));
			if ((i % 8) == 7) {
				flags[currentFlagGroup] = currentFlagList;
				currentFlagGroup++;
				currentFlagList = 0;
			}
		}
	}
}

FlagFile::~FlagFile()
{
}

uint64_t* FlagFile::getFlags()
{
	return flags;
}

void FlagFile::save(uint64_t* flag)
{
	std::string add;

	for (int i = {}; i < NUMBER_OF_FLAGGROUPS; i++) {
		char a;
		for (int j = {}; j < (sizeof(uint64_t)); j++) {
			a = static_cast<char>(flag[i] >> (7-j)*8);
			add += a;
		}
	}
	writeb({ add });
}

void FlagFile::saveEmpty()
{
	std::string empty;
	for (int i = {}; i < NUMBER_OF_FLAGGROUPS; i++) {
		for (int j = {}; j < sizeof(uint64_t); j++) {
			empty += char(0);
		}
	}
	
	writeb({ empty });
}