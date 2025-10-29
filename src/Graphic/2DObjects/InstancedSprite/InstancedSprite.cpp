#include "InstancedSprite.h"

InstancedSprite::InstancedSprite(float layerIn, OpenGLBases::Texture* texture, const std::vector<glm::vec2>& vecIn, float startScale, float startAngle) : _texture(texture), layer(layerIn), locations(vecIn), scale{0.0f}, textureRatio((((float)_texture->getWidth()) / ((float)_texture->getHeight())))
{
	for (int i{}; i < MAXSPRITEINSTANCES; i++) {
		scale[i] = startScale;
		rotations[i] = startAngle;
		float cos = glm::cos(glm::radians(startAngle));
		float sin = glm::sin(glm::radians(startAngle));
		rotMat[i] = {cos, sin, -sin, cos};
	}
}

InstancedSprite::~InstancedSprite()
{
}

void InstancedSprite::attachComponents(OpenGLBases::Shader* shader, OpenGLBases::Model* model)
{
	_shader = shader;
	_fullscreen = model;
}

void InstancedSprite::draw(const GlobalView& gv, const glm::mat4& ext)
{
	if (disabled) {
		return;
	}
	_shader->setUniformMat4f("proj", gv.ortho() * ext);
	_shader->setUniform1f("layer", layer);
	_shader->setUniform1f("textureRatio", textureRatio);
	_shader->setUniform2fv("instancePos", locations);
	_shader->setUniform1fv("scale", MAXSPRITEINSTANCES, scale);
	_shader->setUniformMat2fv("rotations", MAXSPRITEINSTANCES, rotMat);
	

	_fullscreen->bind();
	_texture->activate(_shader);
	_shader->bind();
	
	glDrawElementsInstanced(GL_TRIANGLES, _fullscreen->getCount(), GL_UNSIGNED_INT, nullptr, locations.size());
	
	_shader->unbind();
	_fullscreen->unbind();
	_texture->unbind();
}

void InstancedSprite::changeScale(int index, float scaleIn)
{
	scale[index] = scaleIn;
}

void InstancedSprite::changePos(int index, float x, float y)
{
	locations[index] = { x,y };
}

void InstancedSprite::addPos(const glm::vec2& posToAdd)
{
	locations.push_back(posToAdd);
}

void InstancedSprite::changeRot(int index, float angle)
{
	rotations[index] = angle;
	float cos = glm::cos(glm::radians(angle));
	float sin = glm::sin(glm::radians(angle));
	rotMat[index] = { cos , sin, -sin, cos };
}

void InstancedSprite::swapAllPositions(const std::vector<glm::vec2>& inputPos)
{
	locations = inputPos;
}

float InstancedSprite::getIndexScale(int index) const
{
	return scale[index];
}

glm::vec2 InstancedSprite::getIndexLocations(int index) const
{
	return locations[index];
}

float InstancedSprite::getIndexRotation(int index) const
{
	return rotations[index];
}
