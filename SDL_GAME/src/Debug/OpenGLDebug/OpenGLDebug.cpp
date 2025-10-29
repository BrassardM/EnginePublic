#include "OpenGLDebug.h"

OpenGLDebug::OpenGLDebug()
{
}

OpenGLDebug::~OpenGLDebug()
{
	while (GLenum error = glGetError()) {
		std::cout << "OpenGL Error : "<< error << std::endl;
	}
}
