#include <vector>
#include "FontExtractor/FontExtractor.h"
#pragma once
class FontsExtractor {
public:
	FontsExtractor(std::string path = "res/fonts");
	~FontsExtractor();

	FontsExtractorComponent::FontExtractor operator[](int index) const;
	std::string getFilename(int index) const;
	unsigned int getSize() const;

private:
	FT_Library fLib;
	std::vector<FontsExtractorComponent::FontExtractor> fonts;
	std::vector<std::string> filenames;
};