#pragma once
#include <SDL3/SDL.h>
#include "../Constants.h"
#include "../AudioBuff/AudioBuff.h"

class Sound {
public:
	Sound(AudioBuff* audiobuff, float volume, bool loop = false, int fadeInLength = 0, int fadeOutLength = 0);
	~Sound();

	void play();

	void setFrame(const int& i = 0);	
	float getFloat(const int& i);

	void enableLoop();
	void disableLoop();

	void endSound();

	bool isDone() const;

	float getVol() const;
	void changeVol(float vol);

private:
	void setToOutput();

	AudioBuff* _audiobuff;

	int _wavpos;
	int _toOutput;

	bool _fadeInBool;
	bool _fadeOutBool;

	int _fadeInPos;
	int _fadeOutPos;
	int _fadeOutLength;

	float _fadeVol;

	int _realpos;

	float _volume;
	int _endpos;


	bool _loop;
	bool _over;

	unsigned char* outputbuf;
	bool _ending;
};