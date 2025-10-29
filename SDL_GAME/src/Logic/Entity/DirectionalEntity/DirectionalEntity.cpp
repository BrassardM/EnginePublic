#include "DirectionalEntity.h"

DirectionalEntity::DirectionalEntity(EntityID eid, OpenGLBases::Texture* tex, int x, int y, int z, OpenGLBases::Texture* shadow, OpenGLBases::Model* shadowmod, bool walkInteractable, bool selectInteractable) : Entity(eid, walkInteractable, selectInteractable), tilepos(x, y, z), worldpos(glm::vec3(tilepos)), currentDir(PlayerDir::down)
{
	sprite = new AnimatedBillboard(worldpos.x + TILEOFFSETX,worldpos.y + TILEOFFSETY,worldpos.z + TILEOFFSETZ,0.5f,0.5f,0.5f,tex,DIRECTIONALENTITYANIMWIDTH,DIRECTIONALENTITYANIMHEIGHT);
	object = sprite;
	shad = new Mesh(worldpos.x + TILEOFFSETX + SHADOWOFFSETX, worldpos.y + TILEOFFSETY + SHADOWOFFSETY, worldpos.z + TILEOFFSETZ + SHADOWOFFSETZ, SHADOWSIZEX, 1, SHADOWSIZEZ, 0, 0, 0, shadow, shadowmod);
	sprite->changeFrame(DE_DOWN);
}

DirectionalEntity::~DirectionalEntity()
{
	delete sprite;
	delete shad;
}

void DirectionalEntity::update(Level* lvl)
{
}

void DirectionalEntity::attachToScene(RenderQueue* rq, AudioQueue* aq)
{
	rq->push3d(sprite);
	rq->push3d(shad);
	sprite->enable();
	shad->enable();
}

void DirectionalEntity::initEntity(Level* lvl)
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
		shad->updatePos(worldpos.x + TILEOFFSETX + SHADOWOFFSETX, worldpos.y + TILEOFFSETY + SHADOWOFFSETY, worldpos.z + TILEOFFSETZ + SHADOWOFFSETZ);
	};
	lvl->occupy(tilepos);
	lvl->setEID(getID(), tilepos);
}
