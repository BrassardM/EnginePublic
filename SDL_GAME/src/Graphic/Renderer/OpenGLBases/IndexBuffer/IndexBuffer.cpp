#include "IndexBuffer.h"
#include <GL/glew.h>
OpenGLBases::IndexBuffer::IndexBuffer(unsigned int* data, unsigned int _count) : id{0}, count(_count)
{
	glGenBuffers(1, &id);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, id);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * sizeof(unsigned int), data, GL_STATIC_DRAW);
}

OpenGLBases::IndexBuffer::~IndexBuffer()
{
	glDeleteBuffers(1, &id);
}

void OpenGLBases::IndexBuffer::bind() const
{
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, id);
}

void OpenGLBases::IndexBuffer::unbind() const
{
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

unsigned int OpenGLBases::IndexBuffer::getCount() const
{
	return count;
}
