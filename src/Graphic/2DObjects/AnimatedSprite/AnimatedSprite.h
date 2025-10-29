#include "../../Renderer/OpenGLBases/Model/Model.h"
#include "../../Renderer/OpenGLBases/Texture/Texture.h"
#include "../../Renderer/OpenGLBases/Shader/Shader.h"
#include "../Constants.h"
#include "../../Renderer/GlobalView/GlobalView.h"
#include "../../Renderer/WorldObjects/WorldObjects.h"

#pragma once
class AnimatedSprite : public WorldObjects {
public:
	AnimatedSprite(float x, float y, float scaleIn, float layerIn, OpenGLBases::Texture* texture, unsigned int fw, unsigned int fh);
	~AnimatedSprite();

	static void attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Model* model);
	void draw(const GlobalView& gv, const glm::mat4& ext = { 1.0f }) override;

	void changeFrame(int frame);

	void changeLayer(float layer);

	void changeScale(float scaleIn);
	
	void changePos(float x, float y);

private:
	inline static OpenGLBases::Shader* _shader = nullptr;
	OpenGLBases::Texture* _texture;
	inline static OpenGLBases::Model* _fullscreen = nullptr;

	const float ratioWidth;
	const float ratioHeight;

	const int framewidth;

	int frameX;
	int frameY;

	float posX;
	float posY;

	float scale;
	const float textureRatio;
	float layer;
};