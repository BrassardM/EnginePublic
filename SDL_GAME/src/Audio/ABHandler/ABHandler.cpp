#include "ABHandler.h"
#include <iostream>

ABHandler::ABHandler()
{
}

ABHandler::~ABHandler()
{
	clear();
}

void ABHandler::fill(std::string filename)
{
	clear();
	ABsExtractor absex(filename);
	for (int i{}; i < absex.getSize(); i++) {
		AudioBuff* ab = new AudioBuff{ absex[i].getSpec(), absex[i].getBuf(), absex[i].getLen() };
		abs.push_back(ab);
		indices[absex.getFileName(i)] = i;
	}
}

AudioBuff* ABHandler::operator[](int index)
{
	return abs[index];
}

AudioBuff* ABHandler::operator[](const std::string& index)
{
	return abs[indices[index]];
}

void ABHandler::clear()
{
	indices = {};
	for (AudioBuff* ab : abs) {
		delete ab;
	}
	abs = {};
}
