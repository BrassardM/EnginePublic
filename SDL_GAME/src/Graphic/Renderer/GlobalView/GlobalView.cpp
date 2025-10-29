#include "GlobalView.h"
#include <iostream>

GlobalView::GlobalView(float x, float y, float z, float cox, float coy, float coz) : cameraPos{x,y,z}, cameraOrientation{cox,coy,coz}, fov{ FOV }, near{ NEAR }, far{ FAR }, proj{ 1.0f }, view{ 1.0f }, globalView{ 1.0f }
{
	proj = glm::perspective(glm::radians(fov),  ASPECTRATIOWIDTH / ASPECTRATIOHEIGHT, near, far);
	view = glm::lookAt(cameraPos, cameraPos + cameraOrientation, { 0.0f,1.0f,0.0f });
	globalView = proj * view;
	orthoView = glm::ortho(-1.0f, 1.0f, -1.0f* ASPECTRATIOHEIGHT / ASPECTRATIOWIDTH, 1.0f * ASPECTRATIOHEIGHT / ASPECTRATIOWIDTH, -1.0f, 1.0f);
}

GlobalView::~GlobalView()
{
}

void GlobalView::changePos(glm::vec3 pos)
{
	if (pos != cameraPos) {
		cameraPos = pos;
		view = glm::lookAt(cameraPos, cameraPos + cameraOrientation, { 0.0f,1.0f,0.0f });
		globalView = proj * view;
	}
}

void GlobalView::changeOrientation(glm::vec3 orientation)
{
	if (orientation != cameraOrientation) {
		cameraOrientation = orientation;
		view = glm::lookAt(cameraPos, cameraPos + cameraOrientation, { 0.0f,1.0f,0.0f });
		globalView = proj * view;
	}
}

void GlobalView::changeFogColor(const glm::vec3& fog)
{
	fogColor = fog;
}

void GlobalView::changeFogStart(float start)
{
	fogStart = start;
}

void GlobalView::changeFogEnd(float end)
{
	fogEnd = end;
}

glm::vec3 GlobalView::getEyePos() const
{
	return cameraPos;
}

glm::vec3 GlobalView::getOrientation() const
{
	return cameraOrientation;
}

glm::mat4 GlobalView::operator*() const 
{
	return globalView;
}

glm::mat4 GlobalView::ortho() const
{
	return orthoView;
}

glm::vec3 GlobalView::getFogColor() const
{
	return fogColor;
}

float GlobalView::getFogStart() const
{
	return fogStart;
}

float GlobalView::getFogEnd() const
{
	return fogEnd;
}
