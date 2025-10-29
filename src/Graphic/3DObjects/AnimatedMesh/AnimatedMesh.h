#pragma once
#include "../../Renderer/OpenGLBases/Model/Model.h"
#include "../../Renderer/OpenGLBases/Texture/Texture.h"
#include "../../Renderer/OpenGLBases/Shader/Shader.h"
#include <vector>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "../../Renderer/GlobalView/GlobalView.h"
#include "../Constants.h"
#include "../../Renderer/WorldObjects/WorldObjects.h"


class AnimatedMesh : public WorldObjects {
public:
	AnimatedMesh(float x, float y, float z, float sx, float sy, float sz, float xrot, float yrot, float zrot, OpenGLBases::Texture* texture, OpenGLBases::Model* model, unsigned int fw, unsigned int fh);
	~AnimatedMesh();

	void draw(const GlobalView& globalView, const glm::mat4& ext = { 1.0f }) override;
	void updatePos(float x, float y, float z);
	void updateScale(float sx, float sy, float sz);
	void updateRot(float xrot, float yrot, float zrot);

	void changeFrame(int frame);

	static void attachComponents(OpenGLBases::Shader* shader);

private:
	inline static OpenGLBases::Shader* _shader = nullptr;
	OpenGLBases::Texture* _texture;
	OpenGLBases::Model* _model;

	int frameX;
	int frameY;

	glm::vec3 pos;
	glm::vec3 scale;
	float rotation[3];

	glm::mat4 positionMat;
	glm::mat4 scaleMat;
	glm::mat4 rotationMatX;
	glm::mat4 rotationMatXY;
	glm::mat4 rotationMatXYZ;
	glm::mat4 modelMat;

	const float framewidthratio;
	const float frameheightratio;
	const int framewidth;
};