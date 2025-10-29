#include "ModelsExtractor.h"
#include <filesystem>

ModelsExtractor::ModelsExtractor(std::string path)
{
	for (std::filesystem::directory_entry entry : std::filesystem::directory_iterator(path)) {
		modelsVec.push_back(entry.path().string());
		std::string filename = entry.path().filename().string();
		filename.erase(filename.size() - 4);
		filenames.push_back(filename);
	}
}

ModelsExtractor::~ModelsExtractor()
{
}

ModelsExtractorComponent::ModelExtractor ModelsExtractor::operator[](int index)
{
	return modelsVec[index];
}

std::string ModelsExtractor::getFileName(int index)
{
	return filenames[index];
}

int ModelsExtractor::getSize() const
{
	return (int)modelsVec.size();
}
