#include "ImagesExtractor.h"
#include <filesystem>

ImagesExtractor::ImagesExtractor(std::string path)
{
	for (std::filesystem::directory_entry entry : std::filesystem::directory_iterator(path)) {
		imagesVec.push_back(entry.path().string());
		std::string filename = entry.path().filename().string();
		filename.erase(filename.size() - 4);
		filenames.push_back(filename);
	}
}

ImagesExtractor::~ImagesExtractor()
{
	freeAll();
}

ImagesExtractorComponent::ImageExtractor ImagesExtractor::operator[](int index)
{
	return imagesVec[index];
}

std::string ImagesExtractor::getFileName(int index)
{
	return filenames[index];
}

int ImagesExtractor::getSize() const
{
	return (int)imagesVec.size();
}

void ImagesExtractor::freeAll()
{
	for (ImagesExtractorComponent::ImageExtractor& im : imagesVec) {
		im.freeData();
	}
	imagesVec = {};
	filenames = {};
}


