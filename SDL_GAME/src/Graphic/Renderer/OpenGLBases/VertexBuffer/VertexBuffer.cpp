#include "VertexBuffer.h"
#include <GL/glew.h>
OpenGLBases::VertexBuffer::VertexBuffer(const float* data, unsigned int count) : id{0} 
{
	glGenBuffers(1, &id);
	bind();
	glBufferData(GL_ARRAY_BUFFER, count * sizeof(float), data, GL_STATIC_DRAW);
	unbind();
}

OpenGLBases::VertexBuffer::~VertexBuffer()
{
	glDeleteBuffers(1, &id);
}

void OpenGLBases::VertexBuffer::bind() const
{
	glBindBuffer(GL_ARRAY_BUFFER, id);
}

void OpenGLBases::VertexBuffer::unbind() const
{
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void OpenGLBases::VertexBuffer::resetBuffer(const float* data, unsigned int count)
{
	glDeleteBuffers(1, &id);
	glGenBuffers(1, &id);
	bind();
	glBufferData(GL_ARRAY_BUFFER, count * sizeof(float), data, GL_STATIC_DRAW);
	unbind();
}
