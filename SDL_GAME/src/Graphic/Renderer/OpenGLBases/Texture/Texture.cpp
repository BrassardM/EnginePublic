#include "Texture.h"
#include <GL/glew.h>
#include "iostream"

OpenGLBases::Texture::Texture(unsigned char* data, int width, int height) : id{ 0 }, _width(width), _height(height)
{
	glGenTextures(1, &id);

	bind();

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_SRGB8_ALPHA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(GL_TEXTURE_2D);


	unbind();
}

OpenGLBases::Texture::~Texture()
{
	glDeleteTextures(1, &id);
}

void OpenGLBases::Texture::bind() const
{	
	glBindTexture(GL_TEXTURE_2D, id);
}

void OpenGLBases::Texture::activate(OpenGLBases::Shader* sh, int slot) const
{
	bind();
	glActiveTexture(GL_TEXTURE0 + slot);
	sh->setUniform1i("uTexture", 0 + slot);
}

void OpenGLBases::Texture::unbind() const
{
	glBindTexture(GL_TEXTURE_2D, 0);
}

int OpenGLBases::Texture::getWidth() const
{
	return _width;
}

int OpenGLBases::Texture::getHeight() const
{
	return _height;
}
