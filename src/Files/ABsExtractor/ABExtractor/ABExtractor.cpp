#include "ABExtractor.h"
#include <iostream>

ABsExtractorComponent::ABExtractor::ABExtractor(std::string path)
{
	SDL_LoadWAV(path.c_str(),&wavspec, &wavbuf,&wavlen);
}

ABsExtractorComponent::ABExtractor::~ABExtractor()
{
}

SDL_AudioSpec* ABsExtractorComponent::ABExtractor::getSpec()
{
	return &wavspec;
}

unsigned char* ABsExtractorComponent::ABExtractor::getBuf()
{
	return wavbuf;
}

int ABsExtractorComponent::ABExtractor::getLen()
{
	return int(wavlen);
}

void ABsExtractorComponent::ABExtractor::free()
{
	SDL_free(wavbuf);
}
