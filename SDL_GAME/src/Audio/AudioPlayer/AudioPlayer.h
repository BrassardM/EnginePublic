#include <SDL3/SDL.h>
#include "../Constants.h"
#include "../AudioQueue/AudioQueue.h"
#include "../ABHandler/ABHandler.h"
#pragma once
class AudioPlayer {
public:
	AudioPlayer(ABHandler& _abHand);
	~AudioPlayer();
	void play(AudioQueue* audioQueue);

	static void changeGlobalVolume(float gv);
private:
	SDL_AudioDeviceID audioDevice;
	ABHandler& abHand;
	SDL_AudioSpec desired;
	SDL_AudioStream* audioStream;
	
	inline static float globalVol = 1.0f;
	
	float output[AUDIOBUFFERFLOATREFRESH];
};