#include "ShaderHandler.h"

ShaderHandler::ShaderHandler()
{
}

ShaderHandler::~ShaderHandler()
{
	clear();
}

void ShaderHandler::fill()
{
	clear();
	ShadersExtractor s;
	for (int i{}; i < s.getSize(); i++) {
		OpenGLBases::Shader* sh = new OpenGLBases::Shader{ s[i].getVertexShader(), s[i].getFragmentShader() };
		shaders.push_back(sh);
		indices[s.getFileName(i)] = i;
	}
}

OpenGLBases::Shader* ShaderHandler::operator[](int index)
{
	return (shaders[index]);
}

OpenGLBases::Shader* ShaderHandler::operator[](std::string index)
{
	return (shaders[indices[index]]);
}

void ShaderHandler::clear()
{
	indices = {};
	for (OpenGLBases::Shader* sha : shaders) {
		delete sha;
	}
	shaders = {};
}
