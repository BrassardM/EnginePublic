#include "ScriptableEntity.h"

ScriptableEntity::ScriptableEntity(EntityID eid, OpenGLBases::Texture* tex, int x, int y, int z, OpenGLBases::Texture* shadow, OpenGLBases::Model* shadowmod, bool walkInteractable, bool selectInteractable) : Entity(eid, walkInteractable, selectInteractable), pd{ PlayerDir::down }, moveprogress(0.0f, 1.0f, MOVELENGTHFRAMES, FunctionType::LINEAR), animationTimer({ ANIMLENGTH, ANIMLENGTH }, true), tilepos{ x,y,z }, worldpos{ glm::vec3{ tilepos } }, appeared{true}
{
	sprite = new AnimatedBillboard(worldpos.x + TILEOFFSETX, worldpos.y + TILEOFFSETY, worldpos.z + TILEOFFSETZ, 0.5f, 0.5f, 0.5f, tex, MOVINGENTITYANIMWIDTH, MOVINGENTITYANIMHEIGHT);
	object = sprite;
	shad = new Mesh(worldpos.x + SHADOWOFFSETX + TILEOFFSETX, worldpos.y + SHADOWOFFSETY + TILEOFFSETY, worldpos.z + SHADOWOFFSETZ + TILEOFFSETZ, SHADOWSIZEX, 1, SHADOWSIZEZ, 0, 0, 0, shadow, shadowmod);
	sprite->changeFrame(6);
	sprite->enable();
	shad->enable();
}

ScriptableEntity::~ScriptableEntity()
{
	delete sprite;
	delete shad;
}

void ScriptableEntity::initEntity(Level* lvl)
{
	if (lvl->getTile(glm::round(worldpos)).shadow) {
		shad->disable();
		sprite->changeOverlayCol(PLAYER_SHADOW_COL);
	}
	else if (lvl->getTile(glm::round(worldpos)).rfl) {
		shad->disable();
		sprite->resetOverlay();
	}
	else {
		shad->enable();
		sprite->resetOverlay();
	}
	currentTile = lvl->getTile(tilepos);
	if (dl.isStairs(currentTile.tiletype)) {
		worldpos.y += STAIRMIDPOINT;
		sprite->updatePos(worldpos.x + TILEOFFSETX, worldpos.y + TILEOFFSETY, worldpos.z + TILEOFFSETZ);
		shad->updatePos(worldpos.x + SHADOWOFFSETX + TILEOFFSETX, worldpos.y + SHADOWOFFSETY + TILEOFFSETY, worldpos.z + SHADOWOFFSETZ + TILEOFFSETZ);
	};
	lvl->occupy(tilepos);
	lvl->setEID(getID(), tilepos);
}

void ScriptableEntity::attachToScene(RenderQueue* rq, AudioQueue* aq)
{
	rq->push3d(sprite);
	rq->push3d(shad);
}

void ScriptableEntity::update(Level* lvl)
{
	currentTile = lvl->getTile(tilepos);

	//MOVEMENT END
	if (moveprogress.hasEnded()) {
		moveprogress.stop();
		animationTimer.stop();

		lvl->unoccupy(tilepos);

		tilepos = tilepos + dl.dirLookup(pd);
		if (currentTile.tiletype == dl.getStairType(pd)) {
			tilepos.y += 1;
		}
		if (nextTile == TileType::StairsAbove || nextTile == dl.getStairTypeDown(pd)) {
			tilepos.y -= 1;
		}
		worldpos = glm::vec3(tilepos);
		if (dl.isStairs(nextTile)) {
			worldpos.y += STAIRMIDPOINT;
		}

		lvl->setEID(getID(), tilepos);
	}


	//MOVEMENT
	if (moveprogress.hasStarted()) {
		float mprogress = (*moveprogress);
		if (mprogress <= 0.5f) {
			if (currentTile.tiletype == dl.getStairType(pd)) {
				yOffset = mprogress + stairOffset;
			}
			else if (currentTile.tiletype == dl.getStairTypeDown(pd)) {
				yOffset = -mprogress + stairOffset;
			}
		}
		else {
			if (nextTile == dl.getStairType(pd)) {
				yOffset = (mprogress - 0.5f) + stairOffset + newTileOffset;
			}
			else if (nextTile == TileType::StairsAbove || nextTile == dl.getStairTypeDown(pd)) {
				yOffset = -(mprogress - 0.5f) + stairOffset + newTileOffset;
			}
		}
		worldpos = glm::vec3(tilepos) + glm::vec3(mprogress * glm::vec3(dl.dirLookup(pd))) + glm::vec3(0, yOffset, 0);
	}

	updateGraphics(lvl);
}

void ScriptableEntity::forceMove(Level* lvl, const PlayerDir& playdir)
{
	if (canMove() && appeared) {
		pd = playdir;

		lvl->resetEID(tilepos);
		

		glm::ivec3 stairVec = { 0,0,0 };
		if (pd == dl.reverseLookup(currentTile.tiletype)) {
			stairVec.y = 1;
		}
		if (currentTile.tiletype == dl.getStairType(pd)) {
			nextTile = lvl->getTile(tilepos + dl.dirLookup(pd) + glm::ivec3(0, 1, 0)).tiletype;
		}
		else {
			nextTile = lvl->getTile(tilepos + dl.dirLookup(pd)).tiletype;
		}

		if (nextTile == TileType::StairsAbove) {
			lvl->occupy(tilepos + dl.dirLookup(pd) - glm::ivec3{ 0,1,0 } + stairVec);
		}
		else {
			lvl->occupy(tilepos + dl.dirLookup(pd) + stairVec);
		}
		if (dl.isStairs(currentTile.tiletype)) {
			stairOffset = STAIRMIDPOINT;
		}
		else {
			stairOffset = 0.0f;
		}
		if (currentTile.tiletype == dl.getStairType(pd)) {
			newTileOffset = STAIRMIDPOINT;
		}
		else if (currentTile.tiletype == dl.getStairTypeDown(pd)) {
			newTileOffset = -STAIRMIDPOINT;
		}
		else {
			newTileOffset = 0.0f;
		}
		yOffset = stairOffset;

		moveprogress.play();
		animationTimer.play();
		//MOVEMENT
		if (moveprogress.hasStarted()) {
			float mprogress = (*moveprogress);
			if (mprogress <= 0.5f) {
				if (currentTile.tiletype == dl.getStairType(pd)) {
					yOffset = mprogress + stairOffset;
				}
				else if (currentTile.tiletype == dl.getStairTypeDown(pd)) {
					yOffset = -mprogress + stairOffset;
				}
			}
			else {
				if (nextTile == dl.getStairType(pd)) {
					yOffset = (mprogress - 0.5f) + stairOffset + newTileOffset;
				}
				else if (nextTile == TileType::StairsAbove || nextTile == dl.getStairTypeDown(pd)) {
					yOffset = -(mprogress - 0.5f) + stairOffset + newTileOffset;
				}
			}
			worldpos = glm::vec3(tilepos) + glm::vec3(mprogress * glm::vec3(dl.dirLookup(pd))) + glm::vec3(0, yOffset, 0);
		}
		updateGraphics(lvl);
	}
}

bool ScriptableEntity::canMove()
{
	return (!moveprogress.hasStarted());
}

void ScriptableEntity::disapear(Level* lvl)
{
	appeared = false;
	lvl->unoccupy(tilepos);
	lvl->resetEID(tilepos);
	
	
	sprite->disable();
	shad->disable();
}

void ScriptableEntity::reappear(Level* lvl)
{
	appeared = true;
	lvl->occupy(tilepos);
	lvl->setEID(getID(),tilepos);

	sprite->enable();
	shad->enable();
}

void ScriptableEntity::changePos(Level* lvl, const glm::ivec3& newpos)
{
	lvl->unoccupy(tilepos);
	lvl->resetEID(tilepos);

	tilepos = newpos;
	currentTile = lvl->getTile(tilepos);

	lvl->occupy(tilepos);
	lvl->setEID(getID(), tilepos);
	worldpos = glm::vec3(tilepos);
	if (dl.isStairs(currentTile.tiletype)) {
		worldpos.y += STAIRMIDPOINT;
	}
	updateGraphics(lvl);
}

void ScriptableEntity::updateGraphics(Level* lvl) {
	if (lvl->getTile(glm::round(worldpos)).shadow) {
		shad->disable();
		sprite->changeOverlayCol(PLAYER_SHADOW_COL);
	}
	else if (lvl->getTile(glm::round(worldpos)).rfl) {
		shad->disable();
		sprite->resetOverlay();
	}
	else {
		shad->enable();
		sprite->resetOverlay();
	}
	sprite->updatePos(worldpos.x + TILEOFFSETX, worldpos.y + TILEOFFSETY, worldpos.z + TILEOFFSETZ);
	shad->updatePos(worldpos.x + TILEOFFSETX + SHADOWOFFSETX, worldpos.y + TILEOFFSETY + SHADOWOFFSETY, worldpos.z + TILEOFFSETZ + SHADOWOFFSETZ);
	switch (pd) {
	case(PlayerDir::up):
		if (moveprogress.hasStarted()) {
			sprite->changeFrame(10 + *animationTimer);
		}
		else {
			sprite->changeFrame(9);
		}
		break;
	case(PlayerDir::down):
		if (moveprogress.hasStarted()) {
			sprite->changeFrame(7 + *animationTimer);
		}
		else {
			sprite->changeFrame(6);
		}
		break;
	case(PlayerDir::left):
		if (moveprogress.hasStarted()) {
			sprite->changeFrame(4 + *animationTimer);
		}
		else {
			sprite->changeFrame(3);
		}
		break;
	case(PlayerDir::right):
		if (moveprogress.hasStarted()) {
			sprite->changeFrame(1 + *animationTimer);
		}
		else {
			sprite->changeFrame(0);
		}
		break;
	}
}