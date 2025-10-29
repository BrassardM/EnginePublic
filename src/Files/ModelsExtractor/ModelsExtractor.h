#include "ModelExtractor/ModelExtractor.h"
#pragma once

class ModelsExtractor {
public:
	ModelsExtractor(std::string path = "res/models");
	~ModelsExtractor();

	ModelsExtractorComponent::ModelExtractor operator[](int index);
	std::string getFileName(int index);

	int getSize() const;
private:
	std::vector<ModelsExtractorComponent::ModelExtractor> modelsVec;
	std::vector<std::string> filenames;
};