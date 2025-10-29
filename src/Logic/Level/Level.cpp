#include "Level.h"

Level::Level(const std::vector<RawTile>& tile, const std::vector<RawAnimTile>& animTile, const std::vector<RawLevelMesh>& rlml, const std::vector<RawEventTile>& evt, ModelHandler& mHand, TextureHandler& tHand, const std::vector<RawEntID>& eid, const std::vector<RawReflectFloor>& rrf, const std::vector<RawOcced>& roc)
{
	for (RawTile r : tile) {
		tilepos[r.tilemodel].push_back(r.pos);
		types[r.pos.x][r.pos.y][r.pos.z] = { r.tiletype };
		if (r.tiletype == TileType::StairsRight || r.tiletype == TileType::StairsLeft || r.tiletype == TileType::StairsUp || r.tiletype == TileType::StairsDown) {
			types[r.pos.x][r.pos.y + 1][r.pos.z] = { TileType::StairsAbove };
		}
		used.insert(r.tilemodel);
	}
	for (RawAnimTile r : animTile) {
		tileposAnimated[r.tilemodel].push_back(r.pos);
		types[r.pos.x][r.pos.y][r.pos.z] = { r.tiletype };
		if (r.tiletype == TileType::StairsRight || r.tiletype == TileType::StairsLeft || r.tiletype == TileType::StairsUp || r.tiletype == TileType::StairsDown) {
			types[r.pos.x][r.pos.y + 1][r.pos.z] = { TileType::StairsAbove };
		}
		usedAnimated.insert(r.tilemodel);
	}
	for (RawLevelMesh r : rlml) {
		Mesh* m = new Mesh{ (float)r.pos.x,(float)r.pos.y,(float)r.pos.z,1,1,1,0,0,0,tHand[r.modelTexture], mHand[r.modelName] };
		levelmesh.push_back(m);
		m->enable();
		for (glm::ivec3 ocpos : r.occupiedpos) {
			occupy(ocpos);
		}
		if (r.shad) {
			ColorMesh* c = new ColorMesh((float)r.pos.x, (float)r.pos.y + 0.01f, (float)r.pos.z, 1, 1, 1, 0, 0, 0, SHADOW_COL,SHADOW_ALPHA, mHand[r.shadowName]);
			levelmeshshadow.push_back(c);
			c->enable();
		}
		for (glm::ivec3 shpos : r.shadowPos) {
			types[shpos.x][shpos.y][shpos.z].shadow = true;
		}
	}
	for (RawEventTile r : evt) {
		types[r.pos.x][r.pos.y][r.pos.z].levelEvent.lid = r.id;
	}
	for (RawEntID r : eid) {
		ids.push_back(r.eid);
	}
	for (RawReflectFloor r : rrf) {
		std::vector<OpenGLBases::Texture*> texToPass;
		for (std::string texname : r.texnames) {
			texToPass.push_back(tHand[texname]);
		}
		std::vector<std::vector<glm::vec2>> posToPass;
		for (std::vector<glm::ivec2> v : r.floorpos) {
			std::vector<glm::vec2> toAdd;
			for (glm::ivec2 vecs : v) {
				toAdd.push_back(glm::vec2(vecs));
				types[vecs.x][r.tiley][vecs.y].tiletype = TileType::Walkable;
				types[vecs.x][r.tiley][vecs.y].rfl = true;
			}
			posToPass.push_back(toAdd);
		}
		Rfl* f = new Rfl(texToPass, posToPass, 0.0f, r.y, 0.0f, 1.0f, levelmesh, {});
		f->enable();
		rfls.push_back(f);
	}
	for (RawOcced r : roc) {
		occupy(r.pos);
	}
}

Level::~Level()
{
	for (Mesh* m : levelmesh) {
		delete m;
	}
	for (ColorMesh* cm : levelmeshshadow) {
		delete cm;
	}
	for (Rfl* r : rfls) {
		delete r;
	}
}

LevelTile Level::getTile(const glm::ivec3& pos)
{
	if (types.find(pos.x) == types.end() || types[pos.x].find(pos.y) == types[pos.x].end() || types[pos.x][pos.y].find(pos.z) == types[pos.x][pos.y].end()) {
		return {TileType::Collision, true};
	}
	else {
		return types[pos.x][pos.y][pos.z];;
	}
}

void Level::loadLevel(RenderQueue* render, Tileset* tileset, TilesetAnimated* tilesetAnimated)
{
	tileset->clearPos();
	for (std::string use : used) {
		for (glm::vec3 pos : tilepos[use]) {
			tileset->addPos(use, pos);
		}
	}
	tileset->giveRenderQueue(render);
	tilesetAnimated->clearPos();
	for (std::string use : usedAnimated) {
		for (glm::vec3 pos : tileposAnimated[use]) {
			tilesetAnimated->addPos(use, pos);
		}
	}
	tilesetAnimated->giveRenderQueue(render);
	for (Mesh* m : levelmesh) {
		render->push3d(m);
	}
	for (ColorMesh* cm : levelmeshshadow) {
		render->push3d(cm);
	}
	for (Rfl* r : rfls) {
		render->priorityPush(r);
	}
}

void Level::occupy(const glm::ivec3& pos)
{
	types[pos.x][pos.y][pos.z].occupied = true;
}

void Level::unoccupy(const glm::ivec3& pos)
{
	types[pos.x][pos.y][pos.z].occupied = false;
}

void Level::useEventTile(const glm::ivec3& pos)
{
	types[pos.x][pos.y][pos.z].levelEvent.used = true;
}

void Level::resetEventTile(const glm::ivec3& pos)
{
	types[pos.x][pos.y][pos.z].levelEvent.used = false;
}

void Level::setEID(EntityID id, const glm::ivec3& pos)
{
	types[pos.x][pos.y][pos.z].eid = id;
}

void Level::resetEID(const glm::ivec3& pos)
{
	types[pos.x][pos.y][pos.z].eid = 0;
}

std::vector<EntityID>& Level::getEntities()
{
	return ids;
}

void Level::loadToRFLs(WorldObjects* ab)
{
	AnimatedBillboard* anb = dynamic_cast<AnimatedBillboard*>(ab);
	if (anb) {
		for (Rfl* r : rfls) {
			r->addReflectionBillboard(anb);
		}
	}
	Mesh* mesb = dynamic_cast<Mesh*>(ab);
	if (mesb) {
		for (Rfl* r : rfls) {
			r->addReflectionMesh(mesb);
		}
	}
}
