#include "../Files/ShadersExtractor/ShadersExtractor.h"
#include "../../Renderer/OpenGLBases/Shader/Shader.h"
#include <vector>
#include <unordered_map>
#pragma once
class ShaderHandler {
public:
	ShaderHandler();
	~ShaderHandler();

	void fill();

	OpenGLBases::Shader* operator[](int index);
	OpenGLBases::Shader* operator[](std::string index);
private:
	std::vector<OpenGLBases::Shader*> shaders;
	std::unordered_map<std::string, int> indices;
	void clear();
};