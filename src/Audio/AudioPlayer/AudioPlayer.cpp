#include "AudioPlayer.h"
#include <iostream>

AudioPlayer::AudioPlayer(ABHandler& _abHand) : desired{ AUDIOOUTFORMAT, AUDIOOUTCHANNELS, AUDIOOUTFORMAT }, abHand(_abHand)
{
	audioDevice = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
	audioStream = SDL_CreateAudioStream(&desired, NULL);
	SDL_BindAudioStream(audioDevice, audioStream);
}

AudioPlayer::~AudioPlayer()
{
	SDL_ClearAudioStream(audioStream);
	SDL_CloseAudioDevice(audioDevice);
	SDL_DestroyAudioStream(audioStream);
}

void AudioPlayer::play(AudioQueue* audioQueue)
{
	if (SDL_GetAudioStreamQueued(audioStream) < (int)AUDIOBUFFERREFRESH) {	
		audioQueue->setFrame();
		for (int i{}; i < AUDIOBUFFERFLOATREFRESH; i++) {
			output[i] = globalVol * audioQueue->getFloat(i);
		}
		SDL_PutAudioStreamData(audioStream, output, (unsigned int)AUDIOBUFFERREFRESH);
	}
}

void AudioPlayer::changeGlobalVolume(float gv)
{
	globalVol = gv;
}
