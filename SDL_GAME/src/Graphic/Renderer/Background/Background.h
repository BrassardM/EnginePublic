#include "../../Renderer/OpenGLBases/Model/Model.h"
#include "../../Renderer/OpenGLBases/Texture/Texture.h"
#include "../../Renderer/OpenGLBases/Shader/Shader.h"
#pragma once
class Background {
public:
	Background();
	~Background();

	void changeBackground(OpenGLBases::Texture* texture);
	static void attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Model* model);
	void draw();

private:
	inline static OpenGLBases::Shader* skyShader = nullptr;
	OpenGLBases::Texture* skyTexture;
	inline static OpenGLBases::Model* fullscreen = nullptr;
};