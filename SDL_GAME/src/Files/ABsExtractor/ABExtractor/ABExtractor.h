#pragma once
#include <string>
#include <SDL3/SDL.h>
namespace ABsExtractorComponent {
	class ABExtractor {
	public:
		ABExtractor(std::string path);
		~ABExtractor();

		SDL_AudioSpec* getSpec();
		unsigned char* getBuf();
		int getLen();

		void free();
	private:
		SDL_AudioSpec wavspec;
		unsigned char* wavbuf;
		unsigned int wavlen;
	};
}