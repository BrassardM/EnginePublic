#include "ShadersExtractor.h"
#include <filesystem>

ShadersExtractor::ShadersExtractor()
{
	for (std::filesystem::directory_entry entry : std::filesystem::directory_iterator("res/shaders")) {
		shaderVec.push_back(entry.path().string());
		std::string filename = entry.path().filename().string();
		filename.erase(filename.size() - 7);
		filenames.push_back(filename);
	}
}

ShadersExtractor::~ShadersExtractor()
{
}

ShadersExtractorComponent::ShaderExtractor ShadersExtractor::operator[](int index)
{
	return shaderVec[index];
}

std::string ShadersExtractor::getFileName(int index)
{
	return filenames[index];
}

int ShadersExtractor::getSize() const
{
	return (int)shaderVec.size();
}