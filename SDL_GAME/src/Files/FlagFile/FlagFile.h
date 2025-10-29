#include <cstdint>
#include "../Constants.h"
#include "../FileExtractor/FileExtractor.h"
#pragma once
class FlagFile : public FileExtractor {
public:
	FlagFile();
	~FlagFile();

	uint64_t* getFlags();
	void save(uint64_t* flag);
private:
	void saveEmpty();
	uint64_t flags[NUMBER_OF_FLAGGROUPS];
};