#include "Sound.h"
#include <iostream>

Sound::Sound(AudioBuff* audiobuff, float volume, bool loop, int fadeInLength, int fadeOutLength) : _audiobuff(audiobuff),_wavpos(0), _volume(volume), _over(true), _loop(loop), _fadeVol(1.0f), _ending(false)
{
	if (fadeInLength == 0) {
		_fadeInBool = false;
	}
	else {
		_fadeInBool = true;
	}
	_fadeInPos = AUDIOBUFFERFLOATREFRESH * fadeInLength;

	if (fadeOutLength == 0) {
		_fadeOutBool = false;
	}
	else  {
		_fadeOutBool = true;
	}
	_fadeOutPos = _audiobuff->getLength() / 4 - AUDIOBUFFERFLOATREFRESH * fadeOutLength;
	_fadeOutLength = AUDIOBUFFERFLOATREFRESH * fadeOutLength;
	_endpos = 0;
}

Sound::~Sound()
{
}

void Sound::play()
{
	_ending = false;
	_over = false;
	_wavpos = 0;
	_endpos = 0;
}

void Sound::setFrame(const int& i)
{
	if (!_over) {
		setToOutput();
		if (_wavpos >= _audiobuff->getLength()) {
			if (!_loop) {
				_over = true;
				return;
			}
			else {
				_wavpos = -(4*i);
				setToOutput();
			}
		}
		outputbuf = _audiobuff->getBuffer() + _wavpos;
		_wavpos += AUDIOBUFFERREFRESH;
		_realpos = _wavpos / 4 - AUDIOBUFFERFLOATREFRESH;
	}
}

float Sound::getFloat(const int& i)
{
	if (i >= _toOutput) {
		setFrame(i);
		setToOutput();
	}
	if (_over) {
		return 0.0f;
	}
	else {
		if (_fadeInBool && i%2 == 0 && _realpos + i < _fadeInPos) {
			_fadeVol = (float)(_realpos + i)/(float)_fadeInPos;
		}
		else if (_fadeOutBool && i % 2 == 0 && _realpos + i >= _fadeOutPos) {
			_fadeVol = (float)(_fadeOutLength - _realpos - i + _fadeOutPos) / (float)(_fadeOutLength);
		}
		else if (_fadeOutBool && i % 2 == 0 && _ending) {
			_endpos++;
			_fadeVol = ((float)(_fadeOutLength - _endpos))/(float)(_fadeOutLength);
			if (_endpos == _fadeOutLength) {
				_over = true;
			}
		}
		else if (i % 2 == 0) {
			_fadeVol = 1.0f;
		}
		return ((float*)(outputbuf))[i] * _volume * _fadeVol;
	}
}

void Sound::enableLoop()
{
	_loop = true;
}

void Sound::disableLoop()
{
	_loop = false;
}

void Sound::endSound()
{
	if (_fadeOutBool == true){
		_ending = true;
	}
	else {
		_over = true;
	}
}

bool Sound::isDone() const
{
	return _over;
}

float Sound::getVol() const
{
	return _volume;
}

void Sound::changeVol(float vol)
{
	_volume = vol;
}

void Sound::setToOutput()
{
	_toOutput = (_audiobuff->getLength() - _wavpos) / 4;
}
