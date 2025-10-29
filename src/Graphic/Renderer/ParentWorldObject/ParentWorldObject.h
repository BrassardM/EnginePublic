#include "../WorldObjects/WorldObjects.h"
#include <vector>
#pragma once
class ParentWorldObject : public WorldObjects {
public:
	ParentWorldObject(float x, float y, float z, float sx, float sy, float sz, float xrot, float yrot, float zrot, std::vector<WorldObjects*> children = {});
	~ParentWorldObject();

	glm::mat4& getMat();

	void updatePos(float x, float y, float z);
	void updateScale(float sx, float sy, float sz);
	void updateRot(float xrot, float yrot, float zrot);

	void draw(const GlobalView& globalView, const glm::mat4& ext = { 1.0f }) override;

	void addChild(WorldObjects* obj);
private:
	glm::vec3 pos;
	glm::vec3 scale;
	float rotation[3];

	glm::mat4 positionMat;
	glm::mat4 scaleMat;
	glm::mat4 rotationMatX;
	glm::mat4 rotationMatXY;
	glm::mat4 rotationMatXYZ;
	glm::mat4 modelMat;

	std::vector<WorldObjects*> _children;
};