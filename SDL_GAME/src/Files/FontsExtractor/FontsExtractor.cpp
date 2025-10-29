#include "FontsExtractor.h"
#include "../Debug/Errors/FreetypeError/FreetypeError.h"
#include <filesystem>

FontsExtractor::FontsExtractor(std::string path) : fLib{}
{
	if (FT_Init_FreeType(&fLib)) {
		throw FreetypeError("Error init freetype");
	}
	for (std::filesystem::directory_entry entry : std::filesystem::directory_iterator(path)) {
		fonts.push_back({ fLib,entry.path().string() });
		std::string filename = entry.path().filename().string();
		filename.erase(filename.size() - 4);
		filenames.push_back(filename);
	}
}

FontsExtractor::~FontsExtractor()
{
	for (unsigned int i{}; i < fonts.size(); i++) {
		FT_Done_Face(fonts[i].getFace());
	}
	FT_Done_FreeType(fLib);
}

FontsExtractorComponent::FontExtractor FontsExtractor::operator[](int index) const
{
	return fonts[index];
}

std::string FontsExtractor::getFilename(int index) const
{
	return filenames[index];
}

unsigned int FontsExtractor::getSize() const
{
	return (unsigned int)fonts.size();
}
