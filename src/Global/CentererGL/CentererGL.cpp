#include "CentererGL.h"
#include <GL/glew.h>
#include "../Graphic/Renderer/FramebufferOverlay/FramebufferOverlay.h"
CentererGL::CentererGL() : currentWidth{0}, currentHeight{0}, window{ nullptr }, sizex{0}, sizey{0}
{
}

CentererGL::~CentererGL()
{

}

void CentererGL::init(SDL_Window** windowIn)
{
	window = windowIn;
	center();
	glViewport(0, 0, (unsigned int)RESOLUTIONX, (unsigned int)RESOLUTIONY);
}

void CentererGL::center()
{
	SDL_GetWindowSize(*window, &currentWidth, &currentHeight);
	if (currentWidth != 0 && currentHeight != 0)
	{
		if (ASPECTRATIOHEIGHT * currentWidth >= ASPECTRATIOWIDTH * currentHeight) {
			float size = ASPECTRATIOWIDTH * ((float)currentHeight / ASPECTRATIOHEIGHT);
			sizex = (unsigned int)size;
			sizey = (unsigned int)currentHeight;
			float position = (float)currentWidth * 0.5 - size * 0.5;
			positionx = (int)position;
			positiony = 0;
		}
		else {
			float size = ASPECTRATIOHEIGHT * ((float)currentWidth / ASPECTRATIOWIDTH);
			sizex = (unsigned int)currentWidth;
			sizey = (unsigned int)size;
			float position = (float)currentHeight * 0.5 - size * 0.5;
			positionx = 0;
			positiony = (int)position;
		}
	}
}

void CentererGL::changeToOutputViewport()
{
	glViewport(positionx, positiony, sizex, sizey);
}

void CentererGL::swapWindow()
{
	SDL_GL_SwapWindow(*window);
	glViewport(0, 0, (unsigned int)RESOLUTIONX, (unsigned int)RESOLUTIONY);
}
