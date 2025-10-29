#include "VertexArray.h"

OpenGLBases::VertexArray::VertexArray() : id{ 0 }
{
	glGenVertexArrays(1, &id);
}

OpenGLBases::VertexArray::~VertexArray()
{
	glDeleteVertexArrays(1, &id);
}

void OpenGLBases::VertexArray::addVertex(const VertexBuffer& vb) const
{
	bind();
	vb.bind();
	addpb();
	addtb();
	vb.unbind();
	unbind();
}

void OpenGLBases::VertexArray::bind() const
{
	glBindVertexArray(id);
}

void OpenGLBases::VertexArray::unbind() const
{
	glBindVertexArray(0);
}

void OpenGLBases::VertexArray::addpb() const
{
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,5*sizeof(float), (const void*) 0); // 3 positions
}

void OpenGLBases::VertexArray::addtb() const
{
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (const void*)(sizeof(float) * 3)); // 2 texture coords
}