#include "TextureHandler.h"

TextureHandler::TextureHandler()
{
}

TextureHandler::~TextureHandler()
{
	clear();
}

void TextureHandler::fill(std::string filename)
{
	clear();
	ImagesExtractor im(filename);
	for (int i{}; i < im.getSize(); i++) {
		OpenGLBases::Texture* texAdd = new OpenGLBases::Texture{ im[i].getData(), im[i].getWidth(), im[i].getHeight() };
		textures.push_back(texAdd);
		indices[im.getFileName(i)] = i;
	}
}

OpenGLBases::Texture* TextureHandler::operator[](int index)
{
	return textures[index];
}

OpenGLBases::Texture* TextureHandler::operator[](const std::string& index)
{
	return textures[indices[index]];
}

void TextureHandler::clear()
{
	indices = {};
	for (OpenGLBases::Texture* tex : textures) {
		delete tex;
	}
	textures = {};
}
