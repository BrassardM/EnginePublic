#include "GTextHandler.h"

GTextHandler::GTextHandler()
{
}

GTextHandler::~GTextHandler()
{
	clear();
}

void GTextHandler::fill(std::string filename)
{
	clear();
	GTextExtractor g(filename);
	for (int i{}; i < g.getSize(); i++) {
		gtext.push_back(new GText(g.getMessage(i).c_str()));
		indices[g.getMessageName(i)] = i;
	}
}

std::string* GTextHandler::operator[](int index)
{
	return gtext[index];
}

std::string* GTextHandler::operator[](std::string index)
{
	return gtext[indices[index]];
}

void GTextHandler::clear()
{
	indices = {};
	for (std::string* gt : gtext) {
		delete gt;
	}
	gtext = {};
}
