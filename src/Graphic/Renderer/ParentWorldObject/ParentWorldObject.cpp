#include "ParentWorldObject.h"

ParentWorldObject::ParentWorldObject(float x, float y, float z, float sx, float sy, float sz, float xrot, float yrot, float zrot, std::vector<WorldObjects*> children) : _children(children), pos{ x,y,z }, scale{ sx,sy,sz }, rotation{ xrot,yrot,zrot }, positionMat(1.0f), scaleMat(1.0f), rotationMatXYZ(1.0f), rotationMatXY(1.0f), rotationMatX(1.0f), modelMat(1.0f)
{
	positionMat = glm::translate({ 1.0f }, pos);
	scaleMat = glm::scale({ 1.0f }, scale);
	rotationMatX = glm::rotate({ 1.0f }, glm::radians(rotation[0]), glm::vec3(1.0f, 0.0f, 0.0f));
	rotationMatXY = glm::rotate(rotationMatX, glm::radians(rotation[1]), glm::vec3(0.0f, 1.0f, 0.0f));
	rotationMatXYZ = glm::rotate(rotationMatXY, glm::radians(rotation[2]), glm::vec3(0.0f, 0.0f, 1.0f));
	modelMat = positionMat * scaleMat * rotationMatXYZ;
}

ParentWorldObject::~ParentWorldObject()
{
}

glm::mat4& ParentWorldObject::getMat()
{
    return modelMat;
}

void ParentWorldObject::updatePos(float x, float y, float z)
{
	if (x != pos[0] || y != pos[1] || z != pos[2]) {
		pos = { x,y,z };
		positionMat = glm::translate({ 1.0f }, pos);
		modelMat = positionMat * scaleMat * rotationMatXYZ;
	}
}

void ParentWorldObject::updateScale(float sx, float sy, float sz)
{
	if (sx != scale[0] || sy != scale[1] || sz != scale[2]) {
		scale = { sx,sy,sz };
		scaleMat = glm::scale({ 1.0f }, scale);
		modelMat = positionMat * scaleMat * rotationMatXYZ;
	}
}

void ParentWorldObject::updateRot(float xrot, float yrot, float zrot)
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

void ParentWorldObject::draw(const GlobalView& globalView, const glm::mat4& ext)
{
	if (disabled) {
		return;
	}
	for (WorldObjects* wo : _children) {
		wo->draw(globalView, ext * modelMat);
	}
}

void ParentWorldObject::addChild(WorldObjects* obj)
{
	_children.push_back(obj);
}
