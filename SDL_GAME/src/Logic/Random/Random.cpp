#include "Random.h"

Random::Random(unsigned int max) : _max(max)
{
}

Random::~Random()
{
}

void Random::initRandom()
{
	SDL_GetCurrentTime(&seed);
	SDL_srand(seed);
}

unsigned int Random::operator*() {
	return SDL_rand(_max);
}

bool Random::operator()(const unsigned int& numerator)
{
	return (numerator > (unsigned int)SDL_rand(_max));
}

void Random::operator=(unsigned int& other)
{
	_max = other;
}
