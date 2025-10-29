#include "ABsExtractor.h"

ABsExtractor::ABsExtractor(std::string path)
{
	for (std::filesystem::directory_entry entry : std::filesystem::directory_iterator(path)) {
		abVec.push_back(entry.path().string());
		std::string filename = entry.path().filename().string();
		filename.erase(filename.size() - 4);
		filenames.push_back(filename);
	}
}

ABsExtractor::~ABsExtractor()
{
	freeAll();
}

ABsExtractorComponent::ABExtractor ABsExtractor::operator[](int index)
{
	return abVec[index];
}

std::string ABsExtractor::getFileName(int index)
{
	return filenames[index];
}

int ABsExtractor::getSize() const
{
    return (int)abVec.size();
}

void ABsExtractor::freeAll()
{
	for (ABsExtractorComponent::ABExtractor ab : abVec) {
		ab.free();
	}
}
