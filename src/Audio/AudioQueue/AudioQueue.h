#pragma once
#include "../Sound/Sound.h"
#include <unordered_map>
class AudioQueue {
public:
	AudioQueue();
	~AudioQueue();

	void setSound(int index, Sound* sound);
	void pushSound(Sound* sound);

	void setFrame();
	float getFloat(const int& i);

	void clear();

	Sound* operator[](int index);

	void rmSound(int index);

private:
	std::unordered_map<int,Sound*> _sounds;
	int max;
};