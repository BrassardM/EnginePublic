#pragma once
#include "../FileExtractor/FileExtractor.h"
#include <vector>
class GTextExtractor : public FileExtractor {
public:
	GTextExtractor(std::string filepath = "res/gtext/gametext.gtxt");
	~GTextExtractor();

	int getSize();
	std::string getMessage(int index);
	std::string getMessageName(int index);
private:
	std::vector<std::string> messagenames;
	std::vector<std::string> messages;
};