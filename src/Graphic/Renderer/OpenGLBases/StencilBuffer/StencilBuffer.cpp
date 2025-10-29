#include "StencilBuffer.h"

OpenGLBases::StencilBuffer::StencilBuffer()
{
	if (!inUse) {
		inUse = true;
		modifyBuffer();
		glClear(GL_STENCIL_BUFFER_BIT);
		glEnable(GL_STENCIL_TEST);
	}
}

OpenGLBases::StencilBuffer::~StencilBuffer()
{
	if (inUse) {
		inUse = false;
		useBuffer();
		glClear(GL_STENCIL_BUFFER_BIT);
		glDisable(GL_STENCIL_TEST);
	}
}

void OpenGLBases::StencilBuffer::modifyBuffer() const
{
	glStencilFunc(GL_ALWAYS, 1, 0xFF);
	glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
	glStencilMask(0xFF);
}

void OpenGLBases::StencilBuffer::useBuffer() const
{
	glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
	glStencilFunc(GL_EQUAL, 1, 1);
}

void OpenGLBases::StencilBuffer::useInvertedBuffer() const
{
	glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
	glStencilFunc(GL_NOTEQUAL, 1, 1);
}
