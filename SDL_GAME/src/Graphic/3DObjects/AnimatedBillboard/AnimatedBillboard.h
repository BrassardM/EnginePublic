#include "../../Renderer/OpenGLBases/Model/Model.h"
#include "../../Renderer/OpenGLBases/Shader/Shader.h"
#include "../../Renderer/OpenGLBases/Texture/Texture.h"
#include "../../../Constants.h"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "../../Renderer/GlobalView/GlobalView.h"

#include <iostream>
#include "../../Renderer/WorldObjects/WorldObjects.h"


#pragma once
class AnimatedBillboard : public WorldObjects { // do not parent
public:
	AnimatedBillboard(float x, float y, float z, float sx, float sy, float sz, OpenGLBases::Texture* texture, int fw, int fh);
	~AnimatedBillboard();

	void updatePos(float x, float y, float z);
	void updateScale(float sx, float sy, float sz);
	
	void draw(const GlobalView& globalView, const glm::mat4& ext = { 1.0f }) override;
	void reflect(const GlobalView& globalView, float y);

	void changeTexture(OpenGLBases::Texture* texture);

	void changeFrame(int frame);

	static void attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Model* model);

	static void calcRot(const GlobalView& globalView);

	void resetOverlay();

	void changeOverlayCol(const glm::vec3& oCol);
private:
	inline static OpenGLBases::Shader* _shader = nullptr;
	OpenGLBases::Texture* _texture;
	inline static OpenGLBases::Model* _model = nullptr;

	glm::vec3 pos;
	glm::vec3 scale;
	int frameX;
	int frameY;
	inline static glm::mat4 rotationYZ = {1.0f};
	glm::mat4 positionMat;
	glm::mat4 scaleMat;
	glm::mat4 modelMat;

	glm::vec3 overlayCol;

	inline static glm::mat4 reflMat = glm::scale({ 1.0f }, glm::vec3(1, -1, 1));
	inline static glm::mat4 reflRot = glm::rotate(glm::mat4{ 1.0f }, glm::radians(-90.0f), { 1,0,0 });

	const float framewidthratio;
	const float frameheightratio;
	const int framewidth;

	const float textureRatio;
};