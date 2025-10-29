#pragma once
#include "../../Renderer/OpenGLBases/Model/Model.h"
#include "../../Renderer/OpenGLBases/Texture/Texture.h"
#include "../../Renderer/OpenGLBases/Shader/Shader.h"
#include <vector>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "../../Renderer/GlobalView/GlobalView.h"
#include "../../Renderer/WorldObjects/WorldObjects.h"
class ColorMesh : public WorldObjects {
public:
	ColorMesh(float x, float y, float z, float sx, float sy, float sz, float xrot, float yrot, float zrot, glm::vec3 color, float alpha, OpenGLBases::Model* model);
	~ColorMesh();

	void draw(const GlobalView& globalView, const glm::mat4& ext = { 1.0f }) override;

	void updatePos(float x, float y, float z);
	void updateScale(float sx, float sy, float sz);
	void updateRot(float xrot, float yrot, float zrot);

	void changeCol(const glm::vec3& col);
	void changeAlpha(float alpha);

	static void attachComponents(OpenGLBases::Shader* shader);
private:
	inline static OpenGLBases::Shader* _shader = nullptr;
	OpenGLBases::Model* _model;
	glm::vec3 _color;
	float _alpha;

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