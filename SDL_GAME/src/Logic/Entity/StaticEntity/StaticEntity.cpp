#include "StaticEntity.h"

StaticEntity::StaticEntity(EntityID eid, OpenGLBases::Texture* tex, int x, int y, int z, OpenGLBases::Texture* shadow, OpenGLBases::Model* shadowmod) : Entity(eid),
	tilepos(x,y,z),
	worldpos{ tilepos.x, tilepos.y, tilepos.z}
{
	sprite = new AnimatedBillboard(worldpos.x + TILEOFFSETX,worldpos.y + TILEOFFSETY,worldpos.z + TILEOFFSETZ,0.5f,0.5f,0.5f,tex,1,1);
	object = sprite;
	shad = new Mesh(worldpos.x + SHADOWOFFSETX, worldpos.y + SHADOWOFFSETY, worldpos.z + SHADOWOFFSETZ, SHADOWSIZEX, 1, SHADOWSIZEZ, 0, 0, 0, shadow, shadowmod);
}

StaticEntity::~StaticEntity()
{
	delete sprite;
	delete shad;
}

void StaticEntity::update(Level* lvl)
{
}

void StaticEntity::attachToScene(RenderQueue* rq, AudioQueue* aq)
{
	rq->push3d(sprite);
	sprite->enable();
	rq->push3d(shad);
	shad->enable();
}

void StaticEntity::initEntity(Level* lvl)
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
	if (dl.isStairs(lvl->getTile(tilepos).tiletype)) {
		worldpos.y += STAIRMIDPOINT;
		sprite->updatePos(worldpos.x + TILEOFFSETX, worldpos.y + TILEOFFSETY, worldpos.z + TILEOFFSETZ);
		shad->updatePos(worldpos.x + SHADOWOFFSETX + TILEOFFSETX, worldpos.y + SHADOWOFFSETY + TILEOFFSETY, worldpos.z + SHADOWOFFSETZ + TILEOFFSETZ);
	};
	lvl->occupy(tilepos);
	lvl->setEID(getID(), tilepos);
}
