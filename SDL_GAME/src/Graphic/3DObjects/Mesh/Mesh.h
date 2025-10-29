#include "../../Renderer/OpenGLBases/Model/Model.h"
#include "../../Renderer/OpenGLBases/Texture/Texture.h"
#include "../../Renderer/OpenGLBases/Shader/Shader.h"
#include <vector>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "../../Renderer/GlobalView/GlobalView.h"
#include "../../Renderer/WorldObjects/WorldObjects.h"

#pragma once
class Mesh : public WorldObjects {
public:
	Mesh(float x, float y, float z, float sx, float sy, float sz, float xrot, float yrot, float zrot, OpenGLBases::Texture* texture, OpenGLBases::Model* model);
	~Mesh();

	void draw(const GlobalView& globalView, const glm::mat4& ext = { 1.0f }) override;
	void reflect(const GlobalView& globalView, glm::mat4 extTrans, float _y);
	void updatePos(float x, float y, float z);
	void updateScale(float sx, float sy, float sz);
	void updateRot(float xrot, float yrot, float zrot);

	static void attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Shader* reflshader);
private:
	inline static OpenGLBases::Shader* _shader = nullptr;
	inline static OpenGLBases::Shader* _reflshader = nullptr;
	OpenGLBases::Texture* _texture;
	OpenGLBases::Model* _model;

	glm::vec3 pos;
	glm::vec3 scale;
	float rotation[3];

	glm::mat4 positionMat;
	glm::mat4 scaleMat;
	glm::mat4 rotationMatX;
	glm::mat4 rotationMatXY;
	glm::mat4 rotationMatXYZ;
	glm::mat4 modelMat;
};