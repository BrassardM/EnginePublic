#pragma once
#include "ABExtractor/ABExtractor.h"
#include <vector>
#include <filesystem>
class ABsExtractor {
public:
	ABsExtractor(std::string path = "res/sound");
	~ABsExtractor();

	ABsExtractorComponent::ABExtractor operator[](int index);
	std::string getFileName(int index);
	int getSize() const;

	void freeAll();
private:
	std::vector<ABsExtractorComponent::ABExtractor> abVec;
	std::vector<std::string> filenames;
};