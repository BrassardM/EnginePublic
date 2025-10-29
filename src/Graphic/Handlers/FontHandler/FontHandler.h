#include "../Files/FontsExtractor/FontsExtractor.h"
#include "../../Renderer/OpenGLBases/Font/Font.h"
#include <vector>
#include <unordered_map>

#pragma once
class FontHandler {
public:
	FontHandler();
	~FontHandler();

	void fill(std::string filename = "res/fonts");

	OpenGLBases::Font* operator[](int index);
	OpenGLBases::Font* operator[](std::string index);

	void clear();

private:
	std::vector<OpenGLBases::Font*> fonts = {};
	std::unordered_map<std::string, int> indices = {};
};