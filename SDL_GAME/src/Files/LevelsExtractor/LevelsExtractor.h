#include "LevelExtractor/LevelExtractor.h"
#pragma once

class LevelsExtractor {
public:
	LevelsExtractor(std::string path = "res/levels");
	~LevelsExtractor();

	LevelsExtractorComponent::LevelExtractor operator[](int index);
	std::string getFileName(int index);

	int getSize() const;
private:
	std::vector<LevelsExtractorComponent::LevelExtractor> levelsVec;
	std::vector<std::string> filenames;
};