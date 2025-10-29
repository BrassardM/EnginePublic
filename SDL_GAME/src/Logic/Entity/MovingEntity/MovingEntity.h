#include "../Entity.h"
#include "../../Player/Player.h"
#include "MovingEntityStructs/MovingEntityStructs.h"

#pragma once
class MovingEntity : public Entity {
public:
	MovingEntity(EntityID eid, OpenGLBases::Texture* tex, int x, int y, int z, std::vector<glm::ivec3> moveables, unsigned int moveChance, OpenGLBases::Texture* shadow, OpenGLBases::Model* shadowmod);
	~MovingEntity() override;

	void initEntity(Level* lvl) override;
	
	void attachToScene(RenderQueue* rq, AudioQueue* aq) override;

	void update(Level* lvl) override;

	bool interact(Level* lvl) override {return CANMOVE;}

	void reset(Level* lvl) override {}

protected:
	Mesh* shad;

	AnimatedBillboard* sprite;

	glm::ivec3 tilepos;
	glm::vec3 worldpos;
	DirLookup dl;

	PlayerDir pd;

	std::unordered_map<int, std::unordered_map<int, std::unordered_map<int, PossibleMovements>>> possibleMoves;

	Moving<float> moveprogress;
	Moving<bool> delay;
	StateTimeline animationTimer;
	
	LevelTile currentTile;
	TileType nextTile;

	float yOffset;
	float stairOffset;
	float newTileOffset;
	
	bool inInteraction;

private:
	void move(Level* lvl, const PlayerDir& playdir);
	void updateGraphics(Level* lvl);

	bool checkCanMove(const glm::ivec3& pos, Level* lvl, PlayerDir npd);

	Random movechance;
	Random direction;
};