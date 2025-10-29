#include "../Files/ImagesExtractor/ImagesExtractor.h"
#include "../../Renderer/OpenGLBases/Texture/Texture.h"
#include <vector>
#include <unordered_map>
#pragma once
class TextureHandler {
public:
	TextureHandler();
	~TextureHandler();

	void fill(std::string filename = "res/images");

	OpenGLBases::Texture* operator[](int index);
	OpenGLBases::Texture* operator[](const std::string& index);
private:
	std::vector<OpenGLBases::Texture*> textures;
	std::unordered_map<std::string, int> indices;
	void clear();
};