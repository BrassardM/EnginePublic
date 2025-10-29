#include "AudioQueue.h"

AudioQueue::AudioQueue()
{
}

AudioQueue::~AudioQueue()
{
}

void AudioQueue::setSound(int index, Sound* sound)
{
	_sounds[index] = sound;
	if (index > max) {
		max = index + 1;
	}
}

void AudioQueue::pushSound(Sound* sound)
{
	_sounds[max] = (sound);
	max += 1;
}

void AudioQueue::setFrame()
{
	for (std::pair<int,Sound*> s : _sounds) {
		s.second->setFrame();
	}
}

float AudioQueue::getFloat(const int& i)
{
	float out = 0.0f;
	for (std::pair<int, Sound*> s : _sounds) {
		out += s.second->getFloat(i);
	}
	if (out > 1.0f) {
		return 1.0f;
	}
	return out;
}

void AudioQueue::clear()
{
	max = 0;
	_sounds = {};
}

Sound* AudioQueue::operator[](int index)
{
	return _sounds[index];
}

void AudioQueue::rmSound(int index)
{
	_sounds.erase(index);
}
