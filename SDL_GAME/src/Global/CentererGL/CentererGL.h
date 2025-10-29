#pragma once
#include <SDL3/SDL.h>
#include "../Constants.h"
class CentererGL {
public:
	CentererGL();
	~CentererGL();
	void init(SDL_Window** windowIn);

	void center();
	void changeToOutputViewport();
	void swapWindow();
private:
	unsigned int sizex;
	unsigned int sizey;
	int positionx;
	int positiony;
	int currentWidth, currentHeight;
	SDL_Window** window;
};