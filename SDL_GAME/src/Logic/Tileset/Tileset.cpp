#include "Tileset.h"

Tileset::Tileset(const std::vector<std::pair<std::string,std::string>>& tileset)
{
	mh.fill("res/tileset/models");
	th.fill("res/tileset/textures");

	for (int i{}; i < tileset.size(); i++) {
		tiles[tileset[i].first] = new InstancedMesh(0, 0, 0, 1, 1, 1, th[tileset[i].second], mh[tileset[i].first], {});
	}
}

Tileset::~Tileset()
{
	for (std::pair<std::string, InstancedMesh*> i : tiles) {
		delete i.second;
	}
}

ModelHandler& Tileset::passMH()
{
	return mh;
}

TextureHandler& Tileset::passTH()
{
	return th;
}

void Tileset::addPos(const std::string& tile, const glm::vec3& position)
{
	tiles[tile]->addPos(position);
	tiles[tile]->enable();
	used.insert(tile);
}

void Tileset::clearPos()
{
	for (std::string use : used) {
		tiles[use]->swapAllPositions({});
		tiles[use]->disable();
	}	
	used = {};
}

void Tileset::giveRenderQueue(RenderQueue* rq)
{
	for (std::string use : used) {
		rq->push3d(tiles[use]);
	}
}