#include "../Entity.h"
#pragma once
class StaticEntity : public Entity {
public:
	StaticEntity(EntityID eid, OpenGLBases::Texture* tex, int x, int y, int z, OpenGLBases::Texture* shadow, OpenGLBases::Model* shadowmod);
	~StaticEntity() override;

	void update(Level* lvl) override;

	void attachToScene(RenderQueue* rq, AudioQueue* aq) override;

	void initEntity(Level* lvl) override;

protected:
	Mesh* shad;

	AnimatedBillboard* sprite;

	glm::ivec3 tilepos;
	glm::vec3 worldpos;
	DirLookup dl;
};