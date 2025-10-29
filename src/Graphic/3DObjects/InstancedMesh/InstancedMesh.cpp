#include "InstancedMesh.h"

InstancedMesh::InstancedMesh(float x, float y, float z, float sx, float sy, float sz, OpenGLBases::Texture* texture, OpenGLBases::Model* model, const std::vector<glm::vec3>& inputPos) : _model(model), _texture(texture), positions(inputPos), _scale(sx,sy,sz), _pos(x,y,z)
{

}

InstancedMesh::~InstancedMesh()
{
}

glm::vec3 InstancedMesh::getInstancePos(int instance) const
{
	return positions[instance];
}

void InstancedMesh::draw(const GlobalView& gv, const glm::mat4& ext)
{
	if (disabled) {
		return;
	}
	_shader->setUniform3fv("instancePos", positions);
	_shader->setUniform3f("scale", _scale);
	_shader->setUniformMat4f("uMVP", *gv * ext);
	_shader->setUniform3f("pos", _pos);
	_shader->setUniform3f("camPos", gv.getEyePos());
	_shader->setUniform1f("fEnd", gv.getFogEnd());
	_shader->setUniform1f("fStart", gv.getFogStart());
	_shader->setUniform3f("fogColor", gv.getFogColor());
	_model->bind();
	_texture->activate(_shader);
	_shader->bind();

	glDrawElementsInstanced(GL_TRIANGLES, _model->getCount(), GL_UNSIGNED_INT, nullptr, positions.size());

	_shader->unbind();
	_texture->unbind();
	_model->bind();
}

unsigned int InstancedMesh::getNInstances() const
{
	return positions.size();
}

void InstancedMesh::swapAllPositions(const std::vector<glm::vec3>& inputPos)
{
	positions = inputPos;
}

void InstancedMesh::addPos(const glm::vec3& posToAdd)
{
	positions.push_back(posToAdd);
}

void InstancedMesh::changePositions(int instance, const glm::vec3& changePos)
{
	positions[instance] = changePos;
}

void InstancedMesh::attachComponents(OpenGLBases::Shader* shader)
{
	_shader = shader;
}
