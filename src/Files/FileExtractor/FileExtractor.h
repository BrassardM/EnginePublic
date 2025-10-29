#include <fstream>
#include <list>
#pragma once
class FileExtractor {
protected :
	FileExtractor(std::string fileName);
	~FileExtractor();
	void clearCache();
	std::list<std::string> read();
	std::string readRaw();

	void write(std::list<std::string> input);
	void writeb(std::list<std::string> input);

private : 
	std::list<std::string> cachedRead;
	std::string fileName_;
};