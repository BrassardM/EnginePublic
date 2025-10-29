#include "../../Renderer/OpenGLBases/Model/Model.h"
#include "../../Renderer/OpenGLBases/Texture/Texture.h"
#include "../../Renderer/OpenGLBases/Shader/Shader.h"
#include "../../Renderer/WorldObjects/WorldObjects.h"
#include "../Constants.h"
#pragma once
class AnimatedOverlay : public WorldObjects {
public:
	AnimatedOverlay(OpenGLBases::Texture* texture, unsigned int fw, unsigned int fh);
	~AnimatedOverlay();

	void changeTexture(OpenGLBases::Texture* texture);
	static void attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Model* model);
	void draw(const GlobalView& globalView, const glm::mat4& ext = { 1.0f }) override;
	void changeFrame(int frame);

private:
	inline static OpenGLBases::Shader* _shader = nullptr;
	OpenGLBases::Texture* _texture;
	inline static OpenGLBases::Model* _fullscreen = nullptr;
	
	const float ratioWidth;
	const float ratioHeight;

	const int framewidth;

	int frameX;
	int frameY;
};