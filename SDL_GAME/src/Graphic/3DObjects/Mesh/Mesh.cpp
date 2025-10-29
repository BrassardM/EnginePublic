#include "Mesh.h"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"


#include "../Constants.h"

Mesh::Mesh(float x, float y, float z, float sx, float sy, float sz, float xrot, float yrot, float zrot, OpenGLBases::Texture* texture, OpenGLBases::Model* model) : _texture(texture), _model(model), pos{ x,y,z }, scale{ sx,sy,sz }, rotation{ xrot,yrot,zrot }, positionMat(1.0f), scaleMat(1.0f), rotationMatXYZ(1.0f), rotationMatXY(1.0f), rotationMatX(1.0f), modelMat(1.0f)
{
	positionMat = glm::translate({ 1.0f }, pos);
	scaleMat = glm::scale({ 1.0f }, scale);
	rotationMatX = glm::rotate({ 1.0f }, glm::radians(rotation[0]), glm::vec3(1.0f, 0.0f, 0.0f));
	rotationMatXY = glm::rotate(rotationMatX, glm::radians(rotation[1]), glm::vec3(0.0f, 1.0f, 0.0f));
	rotationMatXYZ = glm::rotate(rotationMatXY, glm::radians(rotation[2]), glm::vec3(0.0f, 0.0f, 1.0f));
	modelMat = positionMat * scaleMat * rotationMatXYZ;
}

Mesh::~Mesh()
{
}

void Mesh::draw(const GlobalView& globalView, const glm::mat4& ext)
{
	if (disabled) {
		return;
	}
	_model->bind();
	_texture->activate(_shader);
	_shader->setUniformMat4f("uMVP", *globalView * ext);
	_shader->setUniformMat4f("modelMat", modelMat);
	_shader->setUniform1f("fEnd", globalView.getFogEnd());
	_shader->setUniform1f("fStart", globalView.getFogStart());
	_shader->setUniform3f("fogColor", globalView.getFogColor());
	_shader->setUniform3f("camPos", globalView.getEyePos());
	_shader->bind();

	glDrawElements(GL_TRIANGLES, _model->getCount(), GL_UNSIGNED_INT, nullptr);

	_shader->unbind();
	_texture->unbind();
	_model->bind();
}

void Mesh::reflect(const GlobalView& globalView, glm::mat4 extTrans, float _y)
{
	if (disabled) {
		return;
	}
	_model->bind();
	_texture->activate(_reflshader);
	_reflshader->setUniform1f("levelFloorY", _y);
	_reflshader->setUniformMat4f("uMVP", *globalView * extTrans);
	_reflshader->setUniformMat4f("modelMat", modelMat);
	_reflshader->setUniform1f("fEnd", globalView.getFogEnd());
	_reflshader->setUniform1f("fStart", globalView.getFogStart());
	_reflshader->setUniform3f("fogColor", globalView.getFogColor());
	_reflshader->setUniform3f("camPos", glm::vec3(globalView.getEyePos().x, _y - pos.y, globalView.getEyePos().z));
	_reflshader->bind();

	glDrawElements(GL_TRIANGLES, _model->getCount(), GL_UNSIGNED_INT, nullptr);

	_reflshader->unbind();
	_texture->unbind();
	_model->bind();
}

void Mesh::updatePos(float x, float y, float z)
{
	if (x != pos[0] || y != pos[1] || z != pos[2]) {
		pos = { x,y,z };
		positionMat = glm::translate({ 1.0f }, pos);
		modelMat = positionMat * scaleMat * rotationMatXYZ;
	}
}

void Mesh::updateScale(float sx, float sy, float sz)
{
	if (sx != scale[0] || sy != scale[1] || sz != scale[2]) {
		scale = { sx,sy,sz };
		scaleMat = glm::scale({ 1.0f }, scale);
		modelMat = positionMat * scaleMat * rotationMatXYZ;
	}
}

void Mesh::updateRot(float xrot, float yrot, float zrot)
{
	if (xrot != rotation[0] || yrot != rotation[1] || zrot != rotation[2]) {
		rotation[0] = xrot;
		rotation[1] = yrot;
		rotation[2] = zrot;
		rotationMatX = glm::rotate({ 1.0f }, glm::radians(rotation[0]), glm::vec3(1.0f, 0.0f, 0.0f));
		rotationMatXY = glm::rotate(rotationMatX, glm::radians(rotation[1]), glm::vec3(0.0f, 1.0f, 0.0f));
		rotationMatXYZ = glm::rotate(rotationMatXY, glm::radians(rotation[2]), glm::vec3(0.0f, 0.0f, 1.0f));
		modelMat = positionMat * scaleMat * rotationMatXYZ;
	}
}

void Mesh::attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Shader* reflshader)
{
	_shader = shader;
	_reflshader = reflshader;
}