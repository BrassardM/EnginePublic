#include "FileExtractor.h"
#include <string>

FileExtractor::FileExtractor(std::string fileName) : fileName_(fileName)
{
	
}

FileExtractor::~FileExtractor()
{
}

void FileExtractor::clearCache()
{
	cachedRead = {};
}

std::list<std::string> FileExtractor::read()
{
	if (cachedRead.empty()) {
		std::ifstream file(fileName_);
		if (file.fail()) {
			std::ofstream createFile(fileName_);
			createFile.close();
			file.open(fileName_);
		}

		std::string add;
		while (!file.eof()) {
			getline(file, add);
			cachedRead.push_back(add);
		}

		file.close();
	}
	return cachedRead;
}

std::string FileExtractor::readRaw()
{
	std::ifstream ifs(fileName_, std::ios::binary);
	if (ifs.fail()) {
		std::ofstream createFile(fileName_);
		createFile.close();
		ifs.open(fileName_);
		return {};
	}
	std::string fileContent((std::istreambuf_iterator<char>(ifs)), (std::istreambuf_iterator<char>()));
	return fileContent;
}

void FileExtractor::write(std::list<std::string> input)
{
	std::ofstream file(fileName_);

	bool first = true;
	for (std::string n : input) {
		if (first) {
			file << n;
			first = false;
		}
		else {
			file << '\n' << n;
		}
	}

	cachedRead = input;
	file.close();
}

void FileExtractor::writeb(std::list<std::string> input)
{
	std::ofstream file(fileName_, std::ios::binary);

	bool first = true;
	for (std::string n : input) {
		if (first) {
			file << n;
			first = false;
		}
		else {
			file << '\n' << n;
		}
	}

	cachedRead = input;
	file.close();
}
