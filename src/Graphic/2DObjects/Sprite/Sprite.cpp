#include "Sprite.h"

Sprite::Sprite(float x, float y, float scaleIn, float zin, OpenGLBases::Texture* texture) : posX(x), posY(y), scale(scaleIn), z(zin), _texture(texture)
{
	textureRatio = (float)_texture->getHeight()/ (float)_texture->getWidth();
}

Sprite::~Sprite()
{
}

void Sprite::draw(const GlobalView& gv, const glm::mat4& ext)
{
	if (disabled) {
		return;
	}
	_shader->setUniformMat4f("proj", gv.ortho() * ext);
	_shader->setUniform1f("scale", scale);
	_shader->setUniform1f("posz", z);

	_shader->setUniform1f("textureRatio", textureRatio);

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

void Sprite::attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Model* model)
{
	_shader = shader;
	_fullscreen = model;
}

void Sprite::changeScale(float scaleIn)
{
	scale = scaleIn;
}

void Sprite::changePos(float x, float y)
{
	posX = x;
	posY = y;
}

void Sprite::changeTexture(OpenGLBases::Texture* texture)
{
	_texture = texture;
	textureRatio = (float)_texture->getHeight() / (float)_texture->getWidth();
}
