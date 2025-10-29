#include "ShaderCompileChecker.h"
#include <iostream>

ShaderCompileChecker::ShaderCompileChecker(unsigned int ida) : id(ida)
{
	
}

ShaderCompileChecker::~ShaderCompileChecker()
{
	int result;
	glGetShaderiv(id, GL_COMPILE_STATUS, &result);
	if (result != GL_TRUE) {
		int length;
		glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
		char* message = new char[length];
		glGetShaderInfoLog(id, length, &length, message);
		std::cout << "FAILED TO COMPILE SHADER : " << message << std::endl;
		delete[] message;
	}
}
