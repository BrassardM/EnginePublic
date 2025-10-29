#include <ft2build.h>
#include FT_FREETYPE_H  
#include <string>
#pragma once
namespace FontsExtractorComponent {
	class FontExtractor {
	public:
		FontExtractor(FT_Library& fLib, std::string filename);
		~FontExtractor();
		FT_Face& getFace();
	private:
		FT_Face f;
	};
}