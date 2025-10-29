#include "AnimatedOverlay.h"
#include <iostream>

AnimatedOverlay::AnimatedOverlay(OpenGLBases::Texture* texture, unsigned int fw, unsigned int fh) : _texture(texture), ratioWidth(1.0f / (float)fw), ratioHeight(1.0f / (float)fh), framewidth(fw), frameX{ 0 }, frameY{0}
{
}

AnimatedOverlay::~AnimatedOverlay()
{
}

void AnimatedOverlay::changeTexture(OpenGLBases::Texture* texture)
{
	_texture = texture;
}

void AnimatedOverlay::attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Model* model)
{
	_fullscreen = model;
	_shader = shader;
}

void AnimatedOverlay::draw(const GlobalView& globalView, const glm::mat4& ext)
{
	if (disabled) {
		return;
	}
	_shader->setUniform1f("ratioWidth", ratioWidth);
	_shader->setUniform1f("ratioHeight", ratioHeight);
	_shader->setUniform1i("frameX", frameX);
	_shader->setUniform1i("frameY", frameY);
	_fullscreen->bind();
	_texture->activate(_shader);
	_shader->bind();

	glDrawElements(GL_TRIANGLES, _fullscreen->getCount(), GL_UNSIGNED_INT, nullptr);

	_shader->unbind();
	_fullscreen->unbind();
	_texture->unbind();
}

void AnimatedOverlay::changeFrame(int frame)
{
	frameX = frame % framewidth;
	frameY = frame / framewidth;
}
