#include "AnimatedInstancedMesh.h"

AnimatedInstancedMesh::AnimatedInstancedMesh(float x, float y, float z, float sx, float sy, float sz, OpenGLBases::Texture* texture, OpenGLBases::Model* model, unsigned int fw, unsigned int fh, const std::vector<glm::vec3>& inputPos) : currentFrame{0}, positions(inputPos), _model(model), _texture(texture), ratioWidth(1.0f / (float)fw), ratioHeight(1.0f / (float)fh), width(fw), pos(x,y,z), scale(sx,sy,sz)
{
}

AnimatedInstancedMesh::~AnimatedInstancedMesh()
{
}

glm::vec3 AnimatedInstancedMesh::getInstancePos(int instance) const
{
	return positions[instance];
}

void AnimatedInstancedMesh::draw(const GlobalView& gv, const glm::mat4& ext)
{
	if (disabled) {
		return;
	}
	_shader->setUniform1i("width", width);
	_shader->setUniform1i("cf", currentFrame);
	_shader->setUniform1f("ratioWidth", ratioWidth);
	_shader->setUniform1f("ratioHeight", ratioHeight);

	_shader->setUniform3f("pos", pos);
	_shader->setUniform3f("scale", scale);

	_shader->setUniform3fv("instancePos", positions);
	_shader->setUniformMat4f("uMVP", *gv * ext);
	_shader->setUniform1f("fEnd", gv.getFogEnd());
	_shader->setUniform1f("fStart", gv.getFogStart());
	_shader->setUniform3f("fogColor", gv.getFogColor());
	_shader->setUniform3f("camPos", gv.getEyePos());
	_model->bind();
	_texture->activate(_shader);
	_shader->bind();

	glDrawElementsInstanced(GL_TRIANGLES, _model->getCount(), GL_UNSIGNED_INT, nullptr, positions.size());

	_shader->unbind();
	_texture->unbind();
	_model->bind();
}

void AnimatedInstancedMesh::changePos(float x, float y, float z)
{
	pos = { x,y,z };
}

void AnimatedInstancedMesh::changeScale(float sx, float sy, float sz)
{
	scale = { sx,sy,sz };
}

unsigned int AnimatedInstancedMesh::getNInstances() const
{
	return positions.size();
}

void AnimatedInstancedMesh::swapAllPositions(const std::vector<glm::vec3>& inputPos)
{
	positions = inputPos;
}

void AnimatedInstancedMesh::addPos(const glm::vec3& posToAdd)
{
	positions.push_back(posToAdd);
}

void AnimatedInstancedMesh::changePositions(int instance, const glm::vec3& changePos)
{
	positions[instance] = changePos;
}

void AnimatedInstancedMesh::changeFrame(int frame)
{
	currentFrame = frame;
}

void AnimatedInstancedMesh::attachComponent(OpenGLBases::Shader* shader)
{
	_shader = shader;
}
