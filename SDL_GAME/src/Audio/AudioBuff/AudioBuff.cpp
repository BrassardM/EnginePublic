#include "AudioBuff.h"
#include "../Constants.h"

AudioBuff::AudioBuff(SDL_AudioSpec* rawSpec, unsigned char* rawbuf, int rawlength)
{
	SDL_AudioSpec desired = { AUDIOOUTFORMAT, AUDIOOUTCHANNELS, AUDIOOUTFORMAT};
	SDL_ConvertAudioSamples(rawSpec, rawbuf, rawlength, &desired, &_buffer, &_length);
}

AudioBuff::~AudioBuff()
{
	SDL_free(_buffer);
}

int AudioBuff::getLength() const
{
	return _length;
}

unsigned char* AudioBuff::getBuffer() const
{
	return _buffer;
}