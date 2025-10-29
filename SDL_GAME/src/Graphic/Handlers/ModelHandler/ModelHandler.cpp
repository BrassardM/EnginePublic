#include "ModelHandler.h"

ModelHandler::ModelHandler()
{
}

ModelHandler::~ModelHandler()
{
	clear();
}

void ModelHandler::fill(std::string filename)
{
	clear();
	ModelsExtractor me(filename);
	for (int i{}; i < me.getSize(); i++) {
		OpenGLBases::Model* mod = new OpenGLBases::Model{ me[i].getVertices(), me[i].getIndices()};
		models.push_back(mod);
		indices[me.getFileName(i)] = i;
	}
}

OpenGLBases::Model* ModelHandler::operator[](int index)
{
	return models[index];
}

OpenGLBases::Model* ModelHandler::operator[](const std::string& index)
{
	return models[indices[index]];
}

void ModelHandler::clear()
{
	indices = {};
	for (OpenGLBases::Model* mod : models) {
		delete mod;
	}
	models = {};
}
