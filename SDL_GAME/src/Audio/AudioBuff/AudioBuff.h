#pragma once
#include <SDL3/SDL.h>

class AudioBuff {
public:
	AudioBuff(SDL_AudioSpec* rawSpec, unsigned char* rawbuf, int rawlength);
	~AudioBuff();

	int getLength() const;
	unsigned char* getBuffer() const;
private:
	unsigned char* _buffer;
	int _length;
};