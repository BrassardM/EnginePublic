#include "../../Player/Player.h"
#pragma once
class ScriptableEntity : public Entity {
public:
	ScriptableEntity(EntityID eid, OpenGLBases::Texture* tex, int x, int y, int z, OpenGLBases::Texture* shadow, OpenGLBases::Model* shadowmod, bool walkInteractable = false, bool selectInteractable = false);
	~ScriptableEntity() override;

	void initEntity(Level* lvl) override;

	void attachToScene(RenderQueue* rq, AudioQueue* aq) override;

	void update(Level* lvl) override;

	void forceMove(Level* lvl, const PlayerDir& playdir);

	bool canMove();

	void disapear(Level* lvl);
	
	void reappear(Level* lvl);

	void changePos(Level* lvl, const glm::ivec3& newpos);
protected:
	Mesh* shad;
	
	AnimatedBillboard* sprite;

	glm::ivec3 tilepos;
	glm::vec3 worldpos;
	DirLookup dl;

	PlayerDir pd;

	Moving<float> moveprogress;
	StateTimeline animationTimer;

	LevelTile currentTile;
	TileType nextTile;

	float yOffset;
	float stairOffset;
	float newTileOffset;

	bool appeared;
private:
	void updateGraphics(Level* lvl);
};