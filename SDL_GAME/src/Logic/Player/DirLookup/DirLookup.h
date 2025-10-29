#include "../PlayerStructs/PlayerStructs.h"
#include "../../Level/LevelStructs/LevelStructs.h"
#include <glm/glm.hpp>
#include "../Constants.h"
#pragma once
class DirLookup {
public:
	DirLookup();
	~DirLookup();

	glm::ivec3 dirLookup(const PlayerDir& pd);
	TileType getStairType(const PlayerDir& pd);
	TileType getStairTypeDown(const PlayerDir& pd);

	PlayerDir reverseLookup(const TileType& tt);

	int inverseFrame(const PlayerDir& pd);

	bool isStairs(const TileType& tt);
private:

};