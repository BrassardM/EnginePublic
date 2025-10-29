#pragma once
#include <SDL3/SDL.h>
class Random {
public:
	Random(unsigned int max = 0);
	~Random();

	
	static void initRandom();

	unsigned int operator*(); // as number

	bool operator()(const unsigned int& numerator); // as odds

	void operator=(unsigned int& other);

private:
	inline static SDL_Time seed = {};

	unsigned int _max;
};