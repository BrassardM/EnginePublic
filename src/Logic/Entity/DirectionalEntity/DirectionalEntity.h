#include "../Entity.h"
#include "../../Player/Player.h"
#pragma once
class DirectionalEntity : public Entity {
public:
	DirectionalEntity(EntityID eid, OpenGLBases::Texture* tex, int x, int y, int z, OpenGLBases::Texture* shadow, OpenGLBases::Model* shadowmod, bool walkInteractable = false, bool selectInteractable = true);
	~DirectionalEntity() override;

	void update(Level* lvl) override;

	void attachToScene(RenderQueue* rq, AudioQueue* aq) override;

	void initEntity(Level* lvl) override;

protected:
	PlayerDir currentDir;

	Mesh* shad;

	AnimatedBillboard* sprite;

	glm::ivec3 tilepos;
	glm::vec3 worldpos;
	DirLookup dl;

	Player* play;
};