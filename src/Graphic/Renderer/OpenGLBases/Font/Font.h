#include <ft2build.h>
#include FT_FREETYPE_H  
#include <map>
#pragma once
namespace OpenGLBases {
	struct Letter {
		float width;
		float height;
		float bearingX;
		float bearingY;
		float advance;

		float coordX;
		float coordY;
		float textureWidth;
		float textureHeight;
	};
	class Font {
	public:
		Font(FT_Face& f);
		~Font();
		void bind();
		void activate();
		void unbind();
		Letter letter(const char& input);
	private:
		void createTexture(unsigned char* atlasBuff);
		unsigned id;
		std::map<unsigned char, Letter> charMap;
	};
}