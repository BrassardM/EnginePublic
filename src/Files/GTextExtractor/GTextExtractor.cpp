#include "GTextExtractor.h"

GTextExtractor::GTextExtractor(std::string filepath) : FileExtractor(filepath)
{
	std::string currentMsgName = {};
	std::string currentMsg = {};
	bool readingMsg = false;
	bool readingName = true;

	std::list<std::string> raw = read();
	for (std::string s : raw) {
		if (s[0] != '#') {
			for (char c : s) {
				if (c == ':' && !readingMsg) {
					readingName = false;
				}
				else if (c == '$' && !readingName) {
					readingMsg = true;
				}
				else if (readingMsg) {
					if (c == '\\') {
						currentMsg += "\n";
					}
					else {
						currentMsg += c;
					}
				}
				else if (readingName) {
					currentMsgName += c;
				}
			}
			if (currentMsg.size() != 0) {
				messagenames.push_back(currentMsgName);
				messages.push_back(currentMsg);
			}
			currentMsgName = {};
			currentMsg = {};
			readingMsg = false;
			readingName = true;
		}
	}
}

GTextExtractor::~GTextExtractor()
{
}

int GTextExtractor::getSize()
{
	return (int)messagenames.size();
}

std::string GTextExtractor::getMessage(int index)
{
	return messages[index];
}

std::string GTextExtractor::getMessageName(int index)
{
	return messagenames[index];
}
