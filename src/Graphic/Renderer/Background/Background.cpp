#include "Background.h"

Background::Background() : skyTexture(nullptr)
{
}

Background::~Background()
{
}

void Background::changeBackground(OpenGLBases::Texture* texture)
{
	skyTexture = texture;
}

void Background::attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Model* model)
{
	fullscreen = model;
	skyShader = shader;
}

void Background::draw()
{
	fullscreen->bind();
	skyTexture->activate(skyShader);
	skyShader->bind();

	glDrawElements(GL_TRIANGLES, fullscreen->getCount(), GL_UNSIGNED_INT, nullptr);

	skyShader->unbind();
	fullscreen->unbind();
	skyTexture->unbind();
}