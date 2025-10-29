#include <GL/glew.h>
#include <iostream>
#pragma once

#ifdef DEBUG
#define PART1 OpenGLDebug* o;
#define PART2 o = new OpenGLDebug;
#define PART3 delete o;
#else 
#define PART1
#define PART2 
#define PART3
#endif

class OpenGLDebug {
public:
	OpenGLDebug();
	~OpenGLDebug();
};