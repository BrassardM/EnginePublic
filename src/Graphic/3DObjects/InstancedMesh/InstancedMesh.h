#include "../../Renderer/OpenGLBases/Model/Model.h"
#include "../../Renderer/OpenGLBases/Texture/Texture.h"
#include "../../Renderer/OpenGLBases/Shader/Shader.h"
#include <vector>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "../../Renderer/GlobalView/GlobalView.h"
#include "../../Renderer/WorldObjects/WorldObjects.h"

#pragma once
class InstancedMesh : public WorldObjects {
public:
	InstancedMesh(float x, float y, float z, float sx, float sy, float sz, OpenGLBases::Texture* texture, OpenGLBases::Model* model, const std::vector<glm::vec3>& inputPos = {});
	~InstancedMesh();

	glm::vec3 getInstancePos(int instance) const;
	void draw(const GlobalView& gv, const glm::mat4& ext = {1.0f}) override;

	unsigned int getNInstances() const;

	void swapAllPositions(const std::vector<glm::vec3>& inputPos);
	void addPos(const glm::vec3& posToAdd);
	void changePositions(int instance, const glm::vec3& changePos);

	static void attachComponents(OpenGLBases::Shader* shader);
private:
	inline static OpenGLBases::Shader* _shader = nullptr;
	OpenGLBases::Texture* _texture;
	OpenGLBases::Model* _model;
	
	glm::vec3 _scale;
	glm::vec3 _pos;

	std::vector<glm::vec3> positions;
};