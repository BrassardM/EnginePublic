#include "ImageExtractor/ImageExtractor.h"
#include <vector>
#pragma once

class ImagesExtractor {
public:
	ImagesExtractor(std::string path = "res/images");
	~ImagesExtractor();

	ImagesExtractorComponent::ImageExtractor operator[](int index);
	std::string getFileName(int index);
	int getSize() const;

	void freeAll();
private:
	std::vector<ImagesExtractorComponent::ImageExtractor> imagesVec;
	std::vector<std::string> filenames;
};