#include "../Level/Level.h"
#include "../Files/LevelsExtractor/LevelsExtractor.h"
#pragma once
class LevelHandler {
public:
	LevelHandler();
	~LevelHandler();

	void fill(ModelHandler& mHand, TextureHandler& tHand, std::string filename = "res/levels");

	Level* operator[](int index);
	Level* operator[](const std::string& index);
private:
	std::vector<Level*> levels;
	std::unordered_map<std::string, int> indices;
	void clear();
};