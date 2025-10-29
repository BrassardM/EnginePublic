#pragma once
#include <GL/glew.h>
#ifdef DEBUG
#define GETSHADERLOG(x) {ShaderCompileChecker s(x);}
#else
#define GETSHADERLOG(x)
#endif
class ShaderCompileChecker {
public:
	ShaderCompileChecker(unsigned int ida);
	~ShaderCompileChecker();
private:
	unsigned int id;
};