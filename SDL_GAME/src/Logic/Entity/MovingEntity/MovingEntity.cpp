#include "MovingEntity.h"

MovingEntity::MovingEntity(EntityID eid, OpenGLBases::Texture* tex, int x, int y, int z, std::vector<glm::ivec3> moveables, unsigned int moveChance, OpenGLBases::Texture* shadow, OpenGLBases::Model* shadowmod) : Entity(eid), pd{ PlayerDir::down }, movechance{ moveChance }, direction{ 4 }, moveprogress(0.0f, 1.0f, MOVELENGTHFRAMES, FunctionType::LINEAR), animationTimer({ ANIMLENGTH, ANIMLENGTH }, true), tilepos{ x,y,z }, worldpos{ glm::vec3{ tilepos } }, delay(false, true, MOVEMENTDELAYNPC, FunctionType::CONSTANT), inInteraction{false}
{
	sprite = new AnimatedBillboard(worldpos.x + TILEOFFSETX, worldpos.y + TILEOFFSETY, worldpos.z + TILEOFFSETZ, 0.5f, 0.5f, 0.5f, tex, MOVINGENTITYANIMWIDTH, MOVINGENTITYANIMHEIGHT);
	object = sprite;
	shad = new Mesh(worldpos.x + TILEOFFSETX + SHADOWOFFSETX, worldpos.y + TILEOFFSETY + SHADOWOFFSETY, worldpos.z + TILEOFFSETZ + SHADOWOFFSETZ, SHADOWSIZEX, 1, SHADOWSIZEZ, 0, 0, 0, shadow, shadowmod);
	sprite->changeFrame(6);
	for (glm::ivec3 i : moveables) {
		possibleMoves[i.x][i.y][i.z - 1].up = true;
		possibleMoves[i.x][i.y][i.z + 1].down = true;
		possibleMoves[i.x - 1][i.y][i.z].left = true;
		possibleMoves[i.x + 1][i.y][i.z].right = true;

		possibleMoves[i.x][i.y - 1][i.z - 1].stairup = true;
		possibleMoves[i.x][i.y - 1][i.z + 1].stairdown = true;
		possibleMoves[i.x - 1][i.y - 1][i.z].stairleft = true;
		possibleMoves[i.x + 1][i.y - 1][i.z].stairright = true;

		possibleMoves[i.x][i.y + 1][i.z - 1].dstairup = true;
		possibleMoves[i.x][i.y + 1][i.z + 1].dstairdown = true;
		possibleMoves[i.x - 1][i.y + 1][i.z].dstairleft = true;
		possibleMoves[i.x + 1][i.y + 1][i.z].dstairright = true;
	}
	sprite->enable();
	shad->enable();
}

MovingEntity::~MovingEntity()
{
	delete sprite;
	delete shad;
}

void MovingEntity::initEntity(Level* lvl)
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
		shad->updatePos(worldpos.x + TILEOFFSETX + SHADOWOFFSETX, worldpos.y + TILEOFFSETY + SHADOWOFFSETY, worldpos.z + TILEOFFSETZ + SHADOWOFFSETZ);
	};
	lvl->occupy(tilepos);
	lvl->setEID(getID(), tilepos);
}

void MovingEntity::attachToScene(RenderQueue* rq, AudioQueue* aq)
{
	rq->push3d(sprite);
	rq->push3d(shad);
}

void MovingEntity::update(Level* lvl)
{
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

	bool delayTimer = *delay || !delay.hasStarted();

	currentTile = lvl->getTile(tilepos);

	if (delay.hasEnded()) {
		delay.stop();
	}
	if (!moveprogress.hasStarted() && !inInteraction) {
		bool movement = false;
		if (movechance(1) && delayTimer) {
			delay.play();
			PlayerDir nextpd = static_cast<PlayerDir>(*direction);
			pd = nextpd;
			switch (nextpd) {
			case(PlayerDir::up):
				if (currentTile.tiletype == dl.getStairType(nextpd) && checkCanMove(tilepos + glm::ivec3{ 0,1,0 } + dl.dirLookup(nextpd), lvl, nextpd)) {
					movement = possibleMoves[tilepos.x][tilepos.y][tilepos.z].stairup;
				}
				else if (lvl->getTile(tilepos + dl.dirLookup(nextpd)).tiletype == TileType::StairsAbove && checkCanMove(tilepos + dl.dirLookup(nextpd), lvl, nextpd)) {
					movement = possibleMoves[tilepos.x][tilepos.y][tilepos.z].dstairup;
				}
				else if (checkCanMove(tilepos + dl.dirLookup(nextpd), lvl, nextpd)) {
					movement = possibleMoves[tilepos.x][tilepos.y][tilepos.z].up;
				}

				if (movement) {
					move(lvl, nextpd);
				}
				break;
			case(PlayerDir::down):
				if (currentTile.tiletype == dl.getStairType(nextpd) && checkCanMove(tilepos + glm::ivec3{ 0,1,0 } + dl.dirLookup(nextpd), lvl, nextpd)) {
					movement = possibleMoves[tilepos.x][tilepos.y][tilepos.z].stairdown;
				}
				else if (lvl->getTile(tilepos + dl.dirLookup(nextpd)).tiletype == TileType::StairsAbove && checkCanMove(tilepos + dl.dirLookup(nextpd), lvl, nextpd)) {
					movement = possibleMoves[tilepos.x][tilepos.y][tilepos.z].dstairdown;
				}
				else if (checkCanMove(tilepos + dl.dirLookup(nextpd), lvl, nextpd)) {
					movement = possibleMoves[tilepos.x][tilepos.y][tilepos.z].down;
				}

				if (movement) {
					move(lvl, nextpd);
				}
				break;
			case(PlayerDir::left):
				if (currentTile.tiletype == dl.getStairType(nextpd) && checkCanMove(tilepos + glm::ivec3{ 0,1,0 } + dl.dirLookup(nextpd), lvl, nextpd)) {
					movement = possibleMoves[tilepos.x][tilepos.y][tilepos.z].stairleft;
				}
				else if (lvl->getTile(tilepos + dl.dirLookup(nextpd)).tiletype == TileType::StairsAbove && checkCanMove(tilepos + dl.dirLookup(nextpd), lvl, nextpd)) {
					movement = possibleMoves[tilepos.x][tilepos.y][tilepos.z].dstairleft;
				}
				else if (checkCanMove(tilepos + dl.dirLookup(nextpd), lvl, nextpd)) {
					movement = possibleMoves[tilepos.x][tilepos.y][tilepos.z].left;
				}

				if (movement) {
					move(lvl, nextpd);
				}
				break;
			case(PlayerDir::right):
				if (currentTile.tiletype == dl.getStairType(nextpd) && checkCanMove(tilepos + glm::ivec3{ 0,1,0 } + dl.dirLookup(nextpd), lvl, nextpd)) {
					movement = possibleMoves[tilepos.x][tilepos.y][tilepos.z].stairright;
				}
				else if (lvl->getTile(tilepos + dl.dirLookup(nextpd)).tiletype == TileType::StairsAbove && checkCanMove(tilepos + dl.dirLookup(nextpd), lvl, nextpd)) {
					movement = possibleMoves[tilepos.x][tilepos.y][tilepos.z].dstairright;
				}
				else if (checkCanMove(tilepos + dl.dirLookup(nextpd), lvl, nextpd)) {
					movement = possibleMoves[tilepos.x][tilepos.y][tilepos.z].right;
				}

				if (movement) {
					move(lvl, nextpd);
				}
				break;
			}
		}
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

void MovingEntity::move(Level* lvl, const PlayerDir& playdir)
{
	delay.stop();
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
}

void MovingEntity::updateGraphics(Level* lvl) {
	sprite->updatePos(worldpos.x + TILEOFFSETX, worldpos.y + TILEOFFSETY, worldpos.z + TILEOFFSETZ);
	shad->updatePos(worldpos.x + TILEOFFSETX + SHADOWOFFSETX, worldpos.y + TILEOFFSETY + SHADOWOFFSETY, worldpos.z + TILEOFFSETZ + SHADOWOFFSETZ);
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

bool MovingEntity::checkCanMove(const glm::ivec3& pos, Level* lvl, PlayerDir npd)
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
		if (npd == PlayerDir::up || currentTile.tiletype == TileType::StairsUp) {
			return true;
		}
		else {
			return false;
		}
		break;
	case (TileType::StairsDown):
		if (npd == PlayerDir::down || currentTile.tiletype == TileType::StairsDown) {
			return true;
		}
		else {
			return false;
		}
		break;
	case (TileType::StairsLeft):
		if (npd == PlayerDir::left || currentTile.tiletype == TileType::StairsLeft) {
			return true;
		}
		else {
			return false;
		}
		break;
	case (TileType::StairsRight):
		if (npd == PlayerDir::right || currentTile.tiletype == TileType::StairsRight) {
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
			if (npd == PlayerDir::right) {
				return true;
			}
			else {
				return false;
			}
			break;
		case (TileType::StairsRight):
			if (npd == PlayerDir::left) {
				return true;
			}
			else {
				return false;
			}
			break;
		case (TileType::StairsUp):
			if (npd == PlayerDir::down) {
				return true;
			}
			else {
				return false;
			}
			break;
		case (TileType::StairsDown):
			if (npd == PlayerDir::up) {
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
