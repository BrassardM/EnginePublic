#pragma once
#include "../../Renderer/OpenGLBases/Model/Model.h"
#include "../../Renderer/OpenGLBases/Texture/Texture.h"
#include "../../Renderer/OpenGLBases/Shader/Shader.h"
#include "../../Renderer/GlobalView/GlobalView.h"
#include "../../Renderer/WorldObjects/WorldObjects.h"

class Overlay : public WorldObjects { // do not parent
public:
	Overlay(OpenGLBases::Texture* texture, float z = -1.0f, float alpha = 1.0f);
	Overlay(glm::vec3 color, float z = -1.0f, float alpha = 1.0f);
	~Overlay();

	static void attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Model* model, OpenGLBases::Shader* colorshader);
	void draw(const GlobalView& gv, const glm::mat4& ext = { 1.0f }) override;

	void changeAlpha(const float& alpha);
private:
	inline static OpenGLBases::Shader* _colorshader = nullptr;
	inline static OpenGLBases::Shader* _shader = nullptr;
	OpenGLBases::Texture* _texture;
	inline static OpenGLBases::Model* _fullscreen = nullptr;

	float _z;
	glm::vec3 _color;
	bool col;
	float _alpha;
};