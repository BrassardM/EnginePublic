#include "../../Renderer/OpenGLBases/Model/Model.h"
#include "../../Renderer/OpenGLBases/Texture/Texture.h"
#include "../../Renderer/OpenGLBases/Shader/Shader.h"
#include "../Constants.h"
#include "../../Renderer/GlobalView/GlobalView.h"
#include "../../Renderer/WorldObjects/WorldObjects.h"
#pragma once
class Sprite : public WorldObjects {
public:
	Sprite(float x, float y, float scaleIn, float zin, OpenGLBases::Texture* texture);
	~Sprite();

	void draw(const GlobalView& gv, const glm::mat4& ext = { 1.0f }) override;

	static void attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Model* model);

	void changeScale(float scaleIn);

	void changePos(float x, float y);

	void changeTexture(OpenGLBases::Texture* texture);

private : 
	inline static OpenGLBases::Shader* _shader = nullptr;
	OpenGLBases::Texture* _texture;
	inline static OpenGLBases::Model* _fullscreen = nullptr;

	float z;
	float posX;
	float posY;

	float textureRatio;

	float scale;
};
