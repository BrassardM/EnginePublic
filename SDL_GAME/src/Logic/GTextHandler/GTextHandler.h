#pragma once
#include "../../Files/GTextExtractor/GTextExtractor.h"
#include <unordered_map>
#include <vector>
#include "GTextStructs/GTextStructs.h"
class GTextHandler {
public:
	GTextHandler();
	~GTextHandler();
	void fill(std::string filename = "res/gtext/gametext.gtxt");

	GText* operator[](int index);
	GText* operator[](std::string index);
private:
	std::vector<GText*> gtext;
	std::unordered_map<std::string, int> indices;
	void clear();
};