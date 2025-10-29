#include "FramebufferOverlay.h"
#include "../Constants.h"
#include <iostream>

FramebufferOverlay::FramebufferOverlay(CentererGL& cgl) : _cgl(cgl)
{
}

FramebufferOverlay::~FramebufferOverlay()
{
	delete fbo;
}

void FramebufferOverlay::create()
{
	fbo = new OpenGLBases::FrameBuffer();
}

void FramebufferOverlay::attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Model* model)
{
	_shader = shader;
	_fullscreen = model;
}

void FramebufferOverlay::draw(OpenGLBases::Shader* shader)
{
	fbo->unbind();
	_cgl.changeToOutputViewport();
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
	if (shader == nullptr) {
		fbo->activateTexture(_shader, 0);
		_shader->bind();
	}
	else {
		fbo->activateTexture(shader, 0);
		shader->bind();
	}
	_fullscreen->bind();

	glDisable(GL_DEPTH_TEST);
	glDrawElements(GL_TRIANGLES, _fullscreen->getCount(), GL_UNSIGNED_INT, nullptr);
	glEnable(GL_DEPTH_TEST);

	_shader->unbind();
	_fullscreen->unbind();
}

void FramebufferOverlay::clear()
{
	fbo->clear();
}

OpenGLBases::FrameBuffer* FramebufferOverlay::operator*()
{
	return fbo;
}
