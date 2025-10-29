#include "Player.h"


Player::Player(OpenGLBases::Texture* tex, int x, int y, int z, AudioBuff* invalidSound, OpenGLBases::Texture* shadow, OpenGLBases::Model* shadowmod) :
	moveprogress(0.0f, 1.0f, MOVELENGTHFRAMES, FunctionType::LINEAR), tilepos(x, y, z), 
	pd{ PlayerDir::down }, 
	worldpos(tilepos.x, tilepos.y, tilepos.z),
	animationTimer({ ANIMLENGTH, ANIMLENGTH }, true),
	delay(false,true,MOVEMENTDELAY,FunctionType::CONSTANT),
	canMove(true),
	yOffset{},
	stairOffset{},
	newTileOffset{},
	hasBuzzed{false}, 
	inEvent{false},
	inEntityInteraction{false},
	currentInteraction{0},
	epos{tilepos},
	interactDelay{false,true,INTERACTDELAY,FunctionType::CONSTANT}
{
	playerAnimated = new AnimatedBillboard(worldpos.x +TILEOFFSETX,worldpos.y + TILEOFFSETY,worldpos.z + TILEOFFSETZ, 0.5f, 0.5f, 0.5f, tex, PLAYERANIMWIDTH, PLAYERANIMHEIGHT);
	playerAnimated->changeFrame(6);
	invalidBuzz = new Sound(invalidSound, INVALIDBUZZVOL);
	shad = new Mesh(worldpos.x + TILEOFFSETX + SHADOWOFFSETX, worldpos.y + TILEOFFSETY + SHADOWOFFSETY, worldpos.z + TILEOFFSETZ + SHADOWOFFSETZ, SHADOWSIZEX, 1, SHADOWSIZEZ, 0, 0, 0, shadow, shadowmod);
}

Player::~Player()
{
	delete playerAnimated;
	delete invalidBuzz;
	delete shad;
}

void Player::changeTexture(OpenGLBases::Texture* tex)
{
	playerAnimated->changeTexture(tex);
}

void Player::update(PlayerMovement pm, Level* lvl)
{
	std::cout << "| X : " << tilepos.x << " | Y : " << tilepos.y << " | Z : " << tilepos.z << " |\n_________________________\n";
	//lvl->dioc();
	//MOVEMENT END
	if (moveprogress.hasEnded()) {
		moveprogress.stop();
		animationTimer.stop();
		canMove = true;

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
	}

	currentTile = lvl->getTile(tilepos);

	//CONTROL
	bool delayTimer = *delay || !delay.hasStarted();
	bool hasCollision = false;
	bool hasMovement = false;
	bool hasDirChange = false;
	PlayerDir newpd;
	if (canMove && !inEvent && !inEntityInteraction) {
		for (int i{}; i < 4; i++) {
			PlayerDir pi = static_cast<PlayerDir>(i);
			if (pm[pi]) {
				if ((pi == pd) && (delayTimer)) {
					glm::ivec3 stairVec = { 0,0,0 };
					if (pd == dl.reverseLookup(currentTile.tiletype)) {
						stairVec.y = 1;
					}

					if (checkCanStand(tilepos + stairVec + dl.dirLookup(pi), lvl)) {
						hasMovement = true;
					}
					else {
						hasCollision = true;
					}
					break;
				}
				else if (pi != pd && delayTimer) {
					hasDirChange = true;
					newpd = pi;
				}
			}
			else {
				if (pi == pd) {
					delay.stop();
				}
			}
		}
	}
	//UPDATE STATE
	if (hasCollision && !hasBuzzed) {
		invalidBuzz->play();
		hasBuzzed = true;
	}
	else if (hasMovement) {
		delay.stop();
		glm::ivec3 stairVec = { 0,0,0 };
		if (pd == dl.reverseLookup(currentTile.tiletype)) {
			stairVec.y = 1;
		}
		canMove = false;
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
	}
	else if (hasDirChange) {
		hasBuzzed = false;
		pd = newpd;
		delay.play();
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
		worldpos = glm::vec3(tilepos) + glm::vec3(mprogress*glm::vec3(dl.dirLookup(pd))) + glm::vec3(0,yOffset,0);
	}


	//UPDATE GRAPHICS
	updateGraphics(lvl);
}

void Player::giveToScene(RenderQueue* rq, AudioQueue* aq)
{
	playerAnimated->enable();
	shad->enable();
	rq->push3d(playerAnimated);
	rq->push3d(shad);
	aq->pushSound(invalidBuzz);
}

void Player::changePos(const glm::ivec3& pos_, Level* lvl)
{
	resetMovement(lvl);
	lvl->unoccupy(tilepos);
	tilepos = pos_;
	worldpos = glm::vec3(tilepos);
	if (dl.isStairs(lvl->getTile(tilepos).tiletype)) {
		worldpos.y += STAIRMIDPOINT;
	}
	lvl->occupy(tilepos);
	updateGraphics(lvl);
}

void Player::getCameraPos(glm::vec3& pos, glm::vec3& orientation, float y, float z) const
{
	pos = { worldpos.x + TILEOFFSETX,worldpos.y + y + TILEOFFSETY,worldpos.z + z + TILEOFFSETZ };
	orientation = { 0,-y,-z };
}

void Player::checkEvent(LevelEvents& le, Level* lvl)
{
	if (!inEvent) {
		epos = tilepos;
	}
	if (lvl->getTile(epos).levelEvent.used == false) {
		if (le.getLevel(lvl->getTile(epos).levelEvent.lid) != nullptr) {
			LevelEvent* levelevent = le.getLevel(lvl->getTile(epos).levelEvent.lid);
			if (levelevent->execute()) {
				inEvent = false;
				lvl->useEventTile(epos);
				if (levelevent->reusable()) {
					lvl->resetEventTile(epos);
				}
				levelevent->reset();
			}
			else {
				inEvent = true;
			}
		}
		else {
			lvl->useEventTile(epos);
		}
	}
}

void Player::forceMovement(Level* lvl, const PlayerDir& playdir)
{
	glm::ivec3 stairVec2 = { 0,0,0 };
	if (pd == dl.reverseLookup(currentTile.tiletype)) {
		stairVec2.y = 1;
	}
	if (nextTile == TileType::StairsAbove) {
		lvl->unoccupy(tilepos + dl.dirLookup(pd) - glm::ivec3{ 0,1,0 } + stairVec2);
	}
	else {
		lvl->unoccupy(tilepos + dl.dirLookup(pd) + stairVec2);
	}

	if (playdir != PlayerDir::ENDOFLOOP) {
		pd = playdir;
	}

	delay.stop();
	glm::ivec3 stairVec = { 0,0,0 };
	if (pd == dl.reverseLookup(currentTile.tiletype)) {
		stairVec.y = 1;
	}
	canMove = false;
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


	//UPDATE GRAPHICS
	updateGraphics(lvl);
}

bool Player::isMoving()
{
	return moveprogress.hasStarted();
}

void Player::changeStandingDirection(Level* lvl, PlayerDir playdir)
{
	resetMovement(lvl);
	pd = playdir;
	updateGraphics(lvl);
}

bool Player::checkCanStand(const glm::ivec3& pos, Level* lvl )
{
	LevelTile lv = lvl->getTile(pos);

	if (lv.occupied == true) {
		return false;
	}
	
	switch (lv.tiletype) {
	case (TileType::Walkable):
		return true;
		break;
	case (TileType::Collision):
		return false;
		break;
	case (TileType::StairsUp):
		if (pd == PlayerDir::up || currentTile.tiletype == TileType::StairsUp) {
			return true;
		}
		else {
			return false;
		}
		break;
	case (TileType::StairsDown):
		if (pd == PlayerDir::down || currentTile.tiletype == TileType::StairsDown) {
			return true;
		}
		else {
			return false;
		}
		break;
	case (TileType::StairsLeft):
		if (pd == PlayerDir::left || currentTile.tiletype == TileType::StairsLeft) {
			return true;
		}
		else {
			return false;
		}
		break;
	case (TileType::StairsRight):
		if (pd == PlayerDir::right || currentTile.tiletype == TileType::StairsRight) {
			return true;
		}
		else {
			return false;
		}
		break;
	case(TileType::StairsAbove):
		lv = lvl->getTile(pos - glm::ivec3(0, 1, 0));
		if (lv.occupied == true) {
			return false;
		}
		switch (lv.tiletype) {
		case (TileType::StairsLeft):
			if (pd == PlayerDir::right) {
				return true;
			}
			else {
				return false;
			}
			break;
		case (TileType::StairsRight):
			if (pd == PlayerDir::left) {
				return true;
			}
			else {
				return false;
			}
			break;
		case (TileType::StairsUp):
			if (pd == PlayerDir::down) {
				return true;
			}
			else {
				return false;
			}
			break;
		case (TileType::StairsDown):
			if (pd == PlayerDir::up) {
				return true;
			}
			else {
				return false;
			}
			break;
		}
		break;
	}
	return false;
}

void Player::updateGraphics(Level* lvl)
{
	playerAnimated->updatePos(worldpos.x + TILEOFFSETX, worldpos.y + TILEOFFSETY, worldpos.z + TILEOFFSETZ);
	shad->updatePos(worldpos.x + SHADOWOFFSETX + TILEOFFSETX, worldpos.y + SHADOWOFFSETY + TILEOFFSETY, worldpos.z + SHADOWOFFSETZ + TILEOFFSETZ);
	if (lvl->getTile(glm::round(worldpos)).shadow) {
		shad->disable();
		playerAnimated->changeOverlayCol(PLAYER_SHADOW_COL);
	}
	else if (lvl->getTile(glm::round(worldpos)).rfl) {
		shad->disable();
		playerAnimated->resetOverlay();
	}
	else {
		shad->enable();
		playerAnimated->resetOverlay();
	}


	switch (pd) {
	case(PlayerDir::up):
		if (moveprogress.hasStarted()) {
			playerAnimated->changeFrame(10 + *animationTimer);
		}
		else {
			playerAnimated->changeFrame(9);
		}
		break;
	case(PlayerDir::down):
		if (moveprogress.hasStarted()) {
			playerAnimated->changeFrame(7 + *animationTimer);
		}
		else {
			playerAnimated->changeFrame(6);
		}
		break;
	case(PlayerDir::left):
		if (moveprogress.hasStarted()) {
			playerAnimated->changeFrame(4 + *animationTimer);
		}
		else {
			playerAnimated->changeFrame(3);
		}
		break;
	case(PlayerDir::right):
		if (moveprogress.hasStarted()) {
			playerAnimated->changeFrame(1 + *animationTimer);
		}
		else {
			playerAnimated->changeFrame(0);
		}
		break;
	}
}

void Player::resetMovement(Level* lvl)
{
	if (canMove) {
		return;
	}
	glm::ivec3 stairVec = { 0,0,0 };
	if (pd == dl.reverseLookup(currentTile.tiletype)) {
		stairVec.y = 1;
	}
	if (nextTile == TileType::StairsAbove) {
		lvl->unoccupy(tilepos + dl.dirLookup(pd) - glm::ivec3{ 0,1,0 } + stairVec);
	}
	else {
		lvl->unoccupy(tilepos + dl.dirLookup(pd) + stairVec);
	}
	moveprogress.stop();
	canMove = true;
	worldpos = glm::vec3(tilepos);
	if (dl.isStairs(lvl->getTile(tilepos).tiletype)) {
		worldpos.y += STAIRMIDPOINT;
	}
}

void Player::checkInteract(bool select, PlayerMovement pm, Level* lvl, EntityGrouping& eg)
{
	bool idel = !interactDelay.hasStarted() || *interactDelay;

	
	if (inEntityInteraction) {
		if (eg.getEntity(currentInteraction)->interact(lvl)) {
			inEntityInteraction = false;
			eg.getEntity(currentInteraction)->reset(lvl);
			interactDelay.play();
		}
		else {
			inEntityInteraction = true;
		}
	}
	else if (!inEvent && !inEntityInteraction && idel) {
		LevelTile lt = lvl->getTile(tilepos + dl.dirLookup(pd));
		if (lt.tiletype == TileType::StairsAbove) {
			currentInteraction = lvl->getTile(tilepos + dl.dirLookup(pd) - glm::ivec3{ 0,1,0 }).eid;
		}
		else if (dl.reverseLookup(currentTile.tiletype) == pd) {
			currentInteraction = lvl->getTile(tilepos + dl.dirLookup(pd) + glm::ivec3(0, 1, 0)).eid;
		}
		else {
			currentInteraction = lt.eid;
		}
		if (currentInteraction != 0 && (((select && eg.getEntity(currentInteraction)->getSelectInteractable()) ) || (pm[pd] && eg.getEntity(currentInteraction)->getWalkInteractable()))) {
			interactDelay.play();
			if (eg.getEntity(currentInteraction)->interact(lvl)) {
				inEntityInteraction = false;
				eg.getEntity(currentInteraction)->reset(lvl);
				interactDelay.play();
			}
			else {
				inEntityInteraction = true;
			}
		}
	}

	if (!select && !inEvent) {
		interactDelay.stop();
	}
}

PlayerDir Player::getPD()
{
	return pd;
}

AnimatedBillboard* Player::getAB()
{
	return playerAnimated;
}
