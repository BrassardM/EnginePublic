#include "Font.h"
#include "../Debug/Errors/FreetypeError/FreetypeError.h"
#include "../Constants.h"
#include <GL/glew.h>

OpenGLBases::Font::Font(FT_Face& f)
{
	FT_Set_Pixel_Sizes(f, 0, FONTSCALE);

	int row = PADDINGSIZE;
	int col = PADDINGSIZE;

	unsigned char atlasBuff[ATLASBUFFERSIZE * ATLASBUFFERSIZE];
	for (int i{}; i < ATLASBUFFERSIZE * ATLASBUFFERSIZE; i++) {
		atlasBuff[i] = 0;
	}
	for (unsigned char c = 32; c < 127; c++) {
		if (FT_Load_Char(f, c, FT_LOAD_RENDER)) {
			throw FreetypeError("Error loading char : \"" + c + '\"');
		}
		if (col + f->glyph->bitmap.width + PADDINGSIZE >= ATLASBUFFERSIZE) {
			col = PADDINGSIZE;
			row += FONTSCALE + PADDINGSIZE;
		}
		charMap.insert(std::pair<char, Letter>(c, { (float)f->glyph->bitmap.width, (float)f->glyph->bitmap.rows, (float)f->glyph->bitmap_left, (float)f->glyph->bitmap_top, (float)f->glyph->advance.x/64, (float)col / (float)ATLASBUFFERSIZE, (float)(row) / (float)ATLASBUFFERSIZE, (float)f->glyph->bitmap.width / (float)ATLASBUFFERSIZE,  (float)(f->glyph->bitmap.rows) / (float)ATLASBUFFERSIZE }));

		for (unsigned int y = 1; y < f->glyph->bitmap.rows; ++y) {
			for (unsigned int x = 0; x < f->glyph->bitmap.width; ++x) {
				atlasBuff[(row + y) * ATLASBUFFERSIZE + col + x] = f->glyph->bitmap.buffer[(f->glyph->bitmap.rows - y) * f->glyph->bitmap.width + x];
			}
		}
		col += f->glyph->bitmap.width + PADDINGSIZE;
	}
	createTexture(atlasBuff);
	unbind();
}

OpenGLBases::Font::~Font()
{
	glDeleteTextures(1, &id);
}

void OpenGLBases::Font::bind()
{
	glBindTexture(GL_TEXTURE_2D, id);
}

void OpenGLBases::Font::activate()
{
	bind();
	glActiveTexture(GL_TEXTURE0);
}

void OpenGLBases::Font::unbind()
{
	glBindTexture(GL_TEXTURE_2D, 0);
}

OpenGLBases::Letter OpenGLBases::Font::letter(const char& input)
{
	return charMap[input];
}

void OpenGLBases::Font::createTexture(unsigned char* atlasBuff)
{
	glGenTextures(1, &id);
	glBindTexture(GL_TEXTURE_2D, id);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, ATLASBUFFERSIZE, ATLASBUFFERSIZE, 0, GL_RED, GL_UNSIGNED_BYTE, atlasBuff);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}

