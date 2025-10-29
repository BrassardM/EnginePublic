#include "../Files/ABsExtractor/ABsExtractor.h"
#include "../AudioBuff/AudioBuff.h"
#include <vector>
#include <unordered_map>
#pragma once
class ABHandler {
public:
	ABHandler();
	~ABHandler();

	void fill(std::string filename = "res/sound");

	AudioBuff* operator[](int index);
	AudioBuff* operator[](const std::string& index);

private:
	std::vector<AudioBuff*> abs;
	std::unordered_map<std::string, int> indices;
	void clear();

};