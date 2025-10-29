#include "ShaderExtractor/ShaderExtractor.h"
#include <vector>
#pragma once
class ShadersExtractor {
public:
	ShadersExtractor();
	~ShadersExtractor();

	ShadersExtractorComponent::ShaderExtractor operator[](int index);
	std::string getFileName(int index);

	int getSize() const;
private:
	std::vector<ShadersExtractorComponent::ShaderExtractor> shaderVec;
	std::vector<std::string> filenames;
};