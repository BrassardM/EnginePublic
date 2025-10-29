#include "AnimatedSprite.h"
#include <iostream>

AnimatedSprite::AnimatedSprite(float x, float y, float scaleIn, float layerIn, OpenGLBases::Texture* texture, unsigned int fw, unsigned int fh) : posX(x), posY(y), scale(scaleIn), layer(layerIn),_texture(texture), ratioWidth(1.0f / (float)fw), ratioHeight(1.0f / (float)fh), framewidth(fw), frameX{ 0 }, frameY{ 0 }, textureRatio((((float)_texture->getWidth() * ratioWidth) / ((float)_texture->getHeight() * ratioHeight)))
{
}

AnimatedSprite::~AnimatedSprite()
{
}

void AnimatedSprite::attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Model* model)
{
	_fullscreen = model;
	_shader = shader;
}

void AnimatedSprite::draw(const GlobalView& gv, const glm::mat4& ext)
{
	if (disabled) {
		return;
	}
	_shader->setUniformMat4f("proj", gv.ortho() * ext);
	_shader->setUniform1f("ratioWidth", ratioWidth);
	_shader->setUniform1f("ratioHeight", ratioHeight);
	_shader->setUniform1i("frameX", frameX);
	_shader->setUniform1i("frameY", frameY);
	_shader->setUniform1f("scale", scale);
	_shader->setUniform1f("textureRatio", textureRatio);
	_shader->setUniform1f("layer", layer);
	_shader->setUniform1f("locationX", posX);
	_shader->setUniform1f("locationY", posY);

	_fullscreen->bind();
	_texture->activate(_shader);
	_shader->bind();
	
	glDrawElements(GL_TRIANGLES, _fullscreen->getCount(), GL_UNSIGNED_INT, nullptr);
	
	_shader->unbind();
	_fullscreen->unbind();
	_texture->unbind();
}

void AnimatedSprite::changeFrame(int frame)
{
	frameX = frame % framewidth;
	frameY = frame / framewidth;
}

void AnimatedSprite::changeLayer(float layerIn)
{
	layer = layerIn;
}

void AnimatedSprite::changeScale(float scaleIn)
{
	scale = scaleIn;
}

void AnimatedSprite::changePos(float x, float y)
{
	posX = x;
	posY = y;
}
