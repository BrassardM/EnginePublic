#include "LevelsExtractor.h"
#include <filesystem>


LevelsExtractor::LevelsExtractor(std::string path)
{
	for (std::filesystem::directory_entry entry : std::filesystem::directory_iterator(path)) {
		levelsVec.push_back(entry.path().string());
		std::string filename = entry.path().filename().string();
		filename.erase(filename.size() - 4);
		filenames.push_back(filename);
	}
}

LevelsExtractor::~LevelsExtractor()
{
}

LevelsExtractorComponent::LevelExtractor LevelsExtractor::operator[](int index)
{
	return levelsVec[index];
}

std::string LevelsExtractor::getFileName(int index)
{
	return filenames[index];
}

int LevelsExtractor::getSize() const
{
	return (int)levelsVec.size();
}
