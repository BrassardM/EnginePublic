#pragma once
#include "../../Renderer/OpenGLBases/Model/Model.h"
#include "../../Renderer/OpenGLBases/Texture/Texture.h"
#include "../../Renderer/OpenGLBases/Shader/Shader.h"
#include "../../Renderer/GlobalView/GlobalView.h"
#include "../../Renderer/WorldObjects/WorldObjects.h"

#include "../Constants.h"
#include <glm/glm.hpp>
#pragma once
class InstancedSprite : public WorldObjects {
public:
	InstancedSprite(float layerIn, OpenGLBases::Texture* texture, const std::vector<glm::vec2>& vecIn, float startScale, float startAngle);
	~InstancedSprite();

	static void attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Model* model);
	void draw(const GlobalView& gv, const glm::mat4& ext = { 1.0f }) override;

	void changeScale(int index, float scaleIn);
	void changePos(int index, float x, float y);
	void addPos(const glm::vec2& posToAdd);
	void changeRot(int index, float angle);

	void swapAllPositions(const std::vector<glm::vec2>& inputPos);

	float getIndexScale(int index) const;
	glm::vec2 getIndexLocations(int index) const;
	float getIndexRotation(int index) const;

private:
	inline static OpenGLBases::Shader* _shader = nullptr;
	OpenGLBases::Texture* _texture;
	inline static OpenGLBases::Model* _fullscreen = nullptr;

	std::vector<glm::vec2> locations;
	glm::mat2 rotMat[MAXSPRITEINSTANCES];

	float scale[MAXSPRITEINSTANCES];
	float rotations[MAXSPRITEINSTANCES];
	const float textureRatio;
	float layer;
};