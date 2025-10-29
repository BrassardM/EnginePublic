#include "Model.h"

OpenGLBases::Model::Model(std::vector<float> vertices, std::vector<unsigned int> indices) : vbo(vertices.data(), (unsigned int)vertices.size()), ibo(indices.data(), (unsigned int)indices.size()), vao(), _vertices(vertices)
{
	vao.addVertex(vbo);
}

OpenGLBases::Model::~Model()
{
}

void OpenGLBases::Model::bind() const
{
	vao.bind();
	ibo.bind();
}

void OpenGLBases::Model::unbind() const
{
	vao.unbind();
	ibo.unbind();
}

unsigned int OpenGLBases::Model::getCount() const
{
	return ibo.getCount();
}

void OpenGLBases::Model::changeVertex(unsigned int index, float x, float y, float z)
{
	_vertices[5 * index] = x;
	_vertices[5 * index + 1] = y;
	_vertices[5 * index + 2] = z;
	vbo.resetBuffer(_vertices.data(), (unsigned int)_vertices.size());
}
