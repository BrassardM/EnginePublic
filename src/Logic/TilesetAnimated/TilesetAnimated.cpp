#include "TilesetAnimated.h"

TilesetAnimated::TilesetAnimated(ModelHandler& tilesetmodels, TextureHandler& tilesettextures, const std::vector<AnimatedTileRaw>& tileset) : mh(tilesetmodels), th(tilesettextures)
{
	for (int i{}; i < tileset.size(); i++) {
		tiles[tileset[i].modelname] = AnimatedTile{ {new AnimatedInstancedMesh(0, 0, 0, 1, 1, 1, th[tileset[i].texturename], mh[tileset[i].modelname], tileset[i].framesX, tileset[i].framesY, {})}, new StateTimeline{ tileset[i].framesX * tileset[i].framesY , int(tileset[i].cyclespeed), true} };
	}
}

TilesetAnimated::~TilesetAnimated()
{
	for (std::pair<std::string, AnimatedTile> i : tiles) {
		delete i.second.mesh;
		delete i.second.cyclespeed;
	}
}

void TilesetAnimated::addPos(const std::string& tile, const glm::vec3& position)
{
	tiles[tile].mesh->addPos(position);
	tiles[tile].mesh->enable();
	tiles[tile].cyclespeed->play();
	used.insert(tile);
}

void TilesetAnimated::clearPos()
{
	for (std::string use : used) {
		tiles[use].mesh->swapAllPositions({});
		tiles[use].mesh->disable();
		tiles[use].cyclespeed->stop();
	}	
	used = {};
}

void TilesetAnimated::giveRenderQueue(RenderQueue* rq)
{
	for (std::string use : used) {
		rq->push3d(tiles[use].mesh);
	}
}

void TilesetAnimated::update()
{
	for (std::string use : used) {
		tiles[use].mesh->changeFrame(tiles[use].cyclespeed->operator*());
	}
}
