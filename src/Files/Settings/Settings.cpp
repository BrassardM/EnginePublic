#include "Settings.h"
#include <SDL3/SDL.h>
#include <string>
#include "../../Constants.h"
#include "Translator/Translator.h"

Settings::Settings() : FileExtractor("settings.op"), keys{INPUTS}
{
	bool start{};
	int nKeys{};
	bool error{};
	EventHandlerComponent::Key keyListTemp[NINPUTS];
	if (checkValidFile()) {
		std::list<std::string> readL(read());
		std::list<std::string>::iterator it = readL.begin();
		std::advance(it, 2);

		bool isBracket{};
		std::string keyStr;
		int pos;

		for (int i{}; i < NINPUTS; i++) {
			isBracket = false;
			keyStr = {};
			pos = {};
			while (!isBracket) {
				keyStr += (*it)[13 + pos];
				pos++;

				if ((*it)[13 + pos] == ']') {
					isBracket = true;
				}
			}

			SettingsComponent::Translator translated(keyStr);
			if (translated.error()) {
				error = true;
				break;
			}
			keyListTemp[i] = translated.translateInt();
			it++;
		}
	}
	else {
		error = true;
	}
	if (error) {
		saveEmpty();
	}
	else {
		for (int i{}; i < NINPUTS; i++) {
			keys[i] = keyListTemp[i];
		}
	}
}

Settings::~Settings()
{
}

EventHandlerComponent::Key Settings::operator[](int index) const
{
	return keys[index];
}

EventHandlerComponent::Key* Settings::operator*()
{
	return keys;
}

void Settings::save(EventHandlerComponent::Key key, int index)
{
	std::list<std::string> writeList(read());
	std::list<std::string>::iterator writeTo = writeList.begin();

	advance(writeTo, 3 + index);
	SettingsComponent::Translator translate(*key);
	std::string writeStr = "\tOPTION " + std::to_string(index) + " : [";
	writeStr += translate.translateString();
	writeStr += "]";
	(*writeTo) = writeStr;
	write(writeList);
}

void Settings::saveEmpty()
{
	std::list<std::string> writeList;
	writeList.push_back("-=-SETTINGS.OP-=-");
	writeList.push_back("{");
	std::string add;
	for (int i = 1; i <= NINPUTS; i++) {
		SettingsComponent::Translator translate(*(keys[i - 1]));
		add = "\tOPTION " + std::to_string(i) + " : [" + translate.translateString() + "]";
		writeList.push_back(add);
	}
	writeList.push_back("}");
	writeList.push_back("-=-SETTINGS.OP-=-");
	write(writeList);
}

bool Settings::checkValidFile()
{
	std::list<std::string> readL(read());
	std::list<std::string>::iterator it = readL.begin();
	
	//first
	if ((*it) != "-=-SETTINGS.OP-=-") {
		return false;
	}
	it++;

	//second
	if ((*it != "{")) {
		return false;
	}
	it++;

	std::string compare;
	for (int i = 1; i <= NINPUTS; i++) {
		compare = "\tOPTION " + std::to_string(i) + " : [";
		for (int j{}; j < 13; j++) {
			if ((*it)[j] != compare[j]) {
				return false;
			}
		}
		if ((*it)[(*it).size() - 1] != ']') {
			return false;
		}
		it++;
	}

	if ((*it != "}")) {
		return false;
	}
	it++;

	if ((*it) != "-=-SETTINGS.OP-=-") {
		return false;
	}
	return true;
}

//-=-SETTINGS.OP-=-
//{
//	OPTION 1 : [KEY]
//	OPTION 2 : [KEY]
//	OPTION 3 : [KEY]
//	OPTION 4 : [KEY]
//	OPTION 5 : [KEY]
//}
//-=-SETTINGS.OP-=-