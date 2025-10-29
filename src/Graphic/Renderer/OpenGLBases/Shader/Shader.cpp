#include "Shader.h"
#define DEBUG
#include "../Debug/ShaderCompileChecker/ShaderCompileChecker.h"
#include <GL/glew.h>
#include <glm/glm.hpp>
#include "glm/gtc/type_ptr.hpp"
#include "../Constants.h"
#include <iostream>


OpenGLBases::Shader::Shader(const std::string& vertexShader, const std::string& fragmentShader)
{
	id = glCreateProgram();
	unsigned int vertid = glCreateShader(GL_VERTEX_SHADER);
	const char* vSrc = vertexShader.c_str();
	glShaderSource(vertid, 1, &vSrc, nullptr);
	glCompileShader(vertid);
	glAttachShader(id, vertid);
	GETSHADERLOG(vertid)

	unsigned int fragid = glCreateShader(GL_FRAGMENT_SHADER);
	const char* fSrc = fragmentShader.c_str();
	glShaderSource(fragid, 1, &fSrc, nullptr);
	glCompileShader(fragid);
	glAttachShader(id, fragid);
	GETSHADERLOG(fragid)

	glLinkProgram(id);
	glValidateProgram(id);
	
	glDeleteShader(vertid);
	glDeleteShader(fragid);

}

OpenGLBases::Shader::~Shader()
{
	glDeleteProgram(id);
}

void OpenGLBases::Shader::bind() const
{
	glUseProgram(id);
}

void OpenGLBases::Shader::unbind() const
{
	glUseProgram(0);
}

void OpenGLBases::Shader::setUniform1i(const std::string& name, int value)
{
	bind();
	glUniform1i(getUniformLocation(name), value);
	unbind();
}

void OpenGLBases::Shader::setUniformMat4f(const std::string& name, const glm::mat4& matrix)
{
	bind();
	glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(matrix));
	unbind();
}

void OpenGLBases::Shader::setUniform1f(const std::string& name, float value)
{
	bind();
	glUniform1f(getUniformLocation(name), value);
	unbind();
}

void OpenGLBases::Shader::setUniform3fv(const std::string& name, const std::vector<glm::vec3>& value)
{
	bind();
	glUniform3fv(getUniformLocation(name), value.size(), glm::value_ptr(value.data()[0]));
	unbind();
}

void OpenGLBases::Shader::setUniform3f(const std::string& name, const glm::vec3& value)
{
	bind();
	glUniform3f(getUniformLocation(name), value.x,value.y,value.z);
	unbind();
}

void OpenGLBases::Shader::setUniform1iv(const std::string& name, unsigned int count, int* value)
{
	bind();
	glUniform1iv(getUniformLocation(name), count, value);
	unbind();
}

void OpenGLBases::Shader::setUniform2fv(const std::string& name, const std::vector<glm::vec2>& value)
{
	bind();
	glUniform2fv(getUniformLocation(name), value.size(), glm::value_ptr(value.data()[0]));
	unbind();
}

void OpenGLBases::Shader::setUniform2f(const std::string& name, const glm::vec2& value)
{
	bind();
	glUniform2f(getUniformLocation(name),value.x, value.y);
	unbind();
}

void OpenGLBases::Shader::setUniform1fv(const std::string& name, unsigned int count, float* value)
{
	bind();
	glUniform1fv(getUniformLocation(name), count, value);
	unbind();
}

void OpenGLBases::Shader::setUniformMat2fv(const std::string& name, unsigned int count, glm::mat2* value)
{
	bind();
	glUniformMatrix2fv(getUniformLocation(name), count, GL_FALSE, glm::value_ptr(value[0]));
	unbind();
}

unsigned int OpenGLBases::Shader::getUniformLocation(const std::string& name)
{
	if (cache.find(name) == cache.end()) {
		cache[name] = glGetUniformLocation(id, name.c_str());
	}
	return cache[name];
}
