#include "../Files/ModelsExtractor/ModelsExtractor.h"
#include "../../Renderer/OpenGLBases/Model/Model.h"
#include <vector>
#include <unordered_map>

#pragma once
class ModelHandler {
public:
	ModelHandler();
	~ModelHandler();

	void fill(std::string filename = "res/models");

	OpenGLBases::Model* operator[](int index);
	OpenGLBases::Model* operator[](const std::string& index);
private:
	std::vector<OpenGLBases::Model*> models;
	std::unordered_map<std::string, int> indices;
	void clear();
};