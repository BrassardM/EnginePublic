#include "LevelHandler.h"

LevelHandler::LevelHandler()
{
}

LevelHandler::~LevelHandler()
{
	clear();
}

void LevelHandler::fill(ModelHandler& mHand, TextureHandler& tHand, std::string filename)
{
	clear();
	LevelsExtractor lv(filename);
	for (int i{}; i < lv.getSize(); i++) {
		Level* lev = new Level{ lv[i].getLevel(), lv[i].getRat() , lv[i].getRlm(), lv[i].getEvt(), mHand, tHand, lv[i].getEid(), lv[i].getRRf(), lv[i].getRoc() };
		levels.push_back(lev);
		indices[lv.getFileName(i)] = i;
	}
}

Level* LevelHandler::operator[](int index)
{
	return levels[index];
}

Level* LevelHandler::operator[](const std::string& index)
{
	return levels[indices[index]];
}

void LevelHandler::clear()
{
	indices = {};
	for (Level* lev : levels) {
		delete lev;
	}
	levels = {};
}
