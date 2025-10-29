#include "FontExtractor.h"
#include "../Debug/Errors/FreetypeError/FreetypeError.h"

FontsExtractorComponent::FontExtractor::FontExtractor(FT_Library& fLib, std::string filename)
{
    if (FT_New_Face(fLib, filename.c_str(), 0, &f)) {
        throw FreetypeError("Cannot load font : \"" + filename + '\"');
    }
}

FontsExtractorComponent::FontExtractor::~FontExtractor()
{
}

FT_Face& FontsExtractorComponent::FontExtractor::getFace()
{
    return f;
}
