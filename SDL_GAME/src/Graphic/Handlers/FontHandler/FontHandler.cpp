#include "FontHandler.h"

FontHandler::FontHandler()
{
}

FontHandler::~FontHandler()
{
	clear();
}

void FontHandler::fill(std::string filename)
{
	clear();
	FontsExtractor fe(filename);
	for (unsigned int i{}; i < fe.getSize(); i++) {
		OpenGLBases::Font* font = new OpenGLBases::Font{ fe[i].getFace() };
		fonts.push_back(font);
		indices[fe.getFilename(i)] = i;
	}
}

OpenGLBases::Font* FontHandler::operator[](int index)
{
	return fonts[index];
}

OpenGLBases::Font* FontHandler::operator[](std::string index)
{
	return fonts[indices[index]];
}

void FontHandler::clear()
{
	indices = {};
	for (OpenGLBases::Font* font : fonts) {
		delete font;
	}
	fonts = {};
}