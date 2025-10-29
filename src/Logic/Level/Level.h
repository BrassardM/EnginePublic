#include "../SceneHandler/Scene/Scene.h"
#include <map>
#include "LevelStructs/LevelStructs.h"
#pragma once


class Level {
public:
	Level(const std::vector<RawTile>& tile, const std::vector<RawAnimTile>& animTile, const std::vector<RawLevelMesh>& rlml, const std::vector<RawEventTile>& evt, ModelHandler& mHand, TextureHandler& tHand, const std::vector<RawEntID>& eid, const std::vector<RawReflectFloor>& rrf, const std::vector<RawOcced>& roc);
	~Level();

	LevelTile getTile(const glm::ivec3& pos);

	void loadLevel(RenderQueue* render, Tileset* tileset, TilesetAnimated* tilesetAnimated);

	void occupy(const glm::ivec3& pos);
	void unoccupy(const glm::ivec3& pos);

	void useEventTile(const glm::ivec3& pos);
	void resetEventTile(const glm::ivec3& pos);

	void setEID(EntityID id, const glm::ivec3& pos);
	void resetEID(const glm::ivec3& pos);

	std::vector<EntityID>& getEntities();

	void loadToRFLs(WorldObjects* ab);

	/*void dioc() {
		for (auto x : types) {
			for (auto y : x.second) {
				for (auto z : y.second) {
					if (z.second.occupied) {
						std::cout << "OCCUPIED X : " << x.first << " Y : " << y.first << " Z : " << z.first;
					}
				}
			}
		}
	}*/

private:
	std::unordered_map<int, std::unordered_map<int, std::unordered_map<int,LevelTile>>> types;
	std::unordered_map<std::string, std::vector<glm::vec3>> tilepos;
	std::unordered_set<std::string> used;
	std::unordered_map<std::string, std::vector<glm::vec3>> tileposAnimated;
	std::unordered_set<std::string> usedAnimated;
	std::vector<Mesh*> levelmesh;
	std::vector<ColorMesh*> levelmeshshadow;
	std::vector<EntityID> ids;
	std::vector<Rfl*> rfls;
};