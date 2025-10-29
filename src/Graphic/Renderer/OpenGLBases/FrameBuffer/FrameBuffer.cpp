#include "FrameBuffer.h"
#include <iostream>

OpenGLBases::FrameBuffer::FrameBuffer(int textureWidth, int textureHeight) : _textureWidth(textureWidth), _textureHeight(textureHeight)
{
	glGenFramebuffers(1, &_id);
	bind();

	glGenTextures(1, &_colorid);
	glBindTexture(GL_TEXTURE_2D, _colorid);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_SRGB8_ALPHA8, _textureWidth, _textureHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, _colorid, 0);

	glGenRenderbuffers(1, &_dsid);
	glBindRenderbuffer(GL_RENDERBUFFER, _dsid);
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, _textureWidth, _textureHeight);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, _dsid);
	unbind();
}

OpenGLBases::FrameBuffer::~FrameBuffer()
{
	glDeleteFramebuffers(1, &_id);
	glDeleteTextures(1, &_colorid);
	glDeleteRenderbuffers(1, &_dsid);
}

void OpenGLBases::FrameBuffer::bind()
{
	glBindFramebuffer(GL_FRAMEBUFFER, _id);
}

void OpenGLBases::FrameBuffer::unbind() const
{
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glBindTexture(GL_TEXTURE_2D, 0);
}

void OpenGLBases::FrameBuffer::bindDraw() const
{
	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, _id);
}

void OpenGLBases::FrameBuffer::bindRead() const
{
	glBindFramebuffer(GL_READ_FRAMEBUFFER, _id);
}

void OpenGLBases::FrameBuffer::clear()
{
	bind();
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}

void OpenGLBases::FrameBuffer::copyDepth(FrameBuffer& _fb)
{
	bindRead();
	_fb.bindDraw();

	glBlitFramebuffer(0,0,_textureWidth,_textureHeight,0,0,_fb.getTextureWidth(), _fb.getTextureHeight(),GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT, GL_NEAREST);
}


void OpenGLBases::FrameBuffer::activateTexture(OpenGLBases::Shader* shader, int slot)
{
	glBindTexture(GL_TEXTURE_2D, _colorid);
	glActiveTexture(GL_TEXTURE0 + slot);
	shader->setUniform1i("uTexture", slot);
}

void OpenGLBases::FrameBuffer::deactivateTexture()
{
	glBindTexture(GL_TEXTURE_2D, 0);
}

unsigned int OpenGLBases::FrameBuffer::getTextureHeight() const
{
	return _textureHeight;
}

unsigned int OpenGLBases::FrameBuffer::getTextureWidth() const
{
	return _textureWidth;
}
