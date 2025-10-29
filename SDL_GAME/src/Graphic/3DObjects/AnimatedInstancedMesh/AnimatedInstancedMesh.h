#include "../../Renderer/OpenGLBases/Model/Model.h"
#include "../../Renderer/OpenGLBases/Texture/Texture.h"
#include "../../Renderer/OpenGLBases/Shader/Shader.h"
#include <vector>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "../../Renderer/GlobalView/GlobalView.h"
#include "../../Renderer/WorldObjects/WorldObjects.h"


#pragma once
class AnimatedInstancedMesh : public WorldObjects {
public:
	AnimatedInstancedMesh(float x, float y, float z, float sx, float sy, float sz, OpenGLBases::Texture* texture, OpenGLBases::Model* model, unsigned int fw, unsigned int fh, const std::vector<glm::vec3>& inputPos = {});
	~AnimatedInstancedMesh();

	glm::vec3 getInstancePos(int instance) const;
	void draw(const GlobalView& gv, const glm::mat4& ext = { 1.0f }) override;

	void changePos(float x, float y, float z);
	void changeScale(float sx, float sy, float sz);

	unsigned int getNInstances() const;

	void swapAllPositions(const std::vector<glm::vec3>& inputPos);
	void addPos(const glm::vec3& posToAdd);
	void changePositions(int instance, const glm::vec3& changePos);
	void changeFrame(int frame);

	static void attachComponent(OpenGLBases::Shader* shader);

private:
	inline static OpenGLBases::Shader* _shader = nullptr;
	OpenGLBases::Texture* _texture;
	OpenGLBases::Model* _model;

	std::vector<glm::vec3> positions;
	int currentFrame;
	float ratioWidth;
	float ratioHeight;
	int width;
	glm::vec3 pos;
	glm::vec3 scale;
};