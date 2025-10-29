#include <glm/glm.hpp>
#include "../SceneHandler/Scene/Scene.h"
#include "../Level/Level.h"
#include "PlayerStructs/PlayerStructs.h"
#include "DirLookup/DirLookup.h"
#include "../LevelEvents/LevelEvents.h"
#include "../Entity/EntityGrouping/EntityGrouping.h"
#pragma once

class Player {
public:
	Player(OpenGLBases::Texture* tex, int x, int y, int z, AudioBuff* invalidSound, OpenGLBases::Texture* shadow, OpenGLBases::Model* shadowmod);
	~Player();

	void changeTexture(OpenGLBases::Texture* tex);

	void update(PlayerMovement pm, Level* lvl);
	void giveToScene(RenderQueue* rq, AudioQueue* aq);

	void changePos(const glm::ivec3& pos_, Level* lvl);

	void getCameraPos(glm::vec3& pos, glm::vec3& orientation,float y, float z) const;

	void checkEvent(LevelEvents& le, Level* lvl);

	void forceMovement(Level* lvl, const PlayerDir& playdir = PlayerDir::ENDOFLOOP);

	bool isMoving();

	void changeStandingDirection(Level* lvl, PlayerDir playdir);

	void resetMovement(Level* lvl);

	void checkInteract(bool select, PlayerMovement pm, Level* lvl, EntityGrouping& eg);

	PlayerDir getPD();

	AnimatedBillboard* getAB();

private:
	bool checkCanStand(const glm::ivec3& pos, Level* lvl);

	DirLookup dl;

	bool canMove;
	bool inEvent;
	
	bool inEntityInteraction;

	EntityID currentInteraction;

	PlayerDir pd;
	glm::ivec3 tilepos;
	glm::vec3 worldpos;

	Moving<float> moveprogress;
	Moving<bool> delay;
	Moving<bool> interactDelay;

	bool hasBuzzed;

	StateTimeline animationTimer;

	AnimatedBillboard* playerAnimated;
	Mesh* shad;
	Sound* invalidBuzz;

	LevelTile currentTile;
	TileType nextTile;

	float yOffset;
	float stairOffset;
	float newTileOffset;

	glm::ivec3 epos;

	void updateGraphics(Level* lvl);
};