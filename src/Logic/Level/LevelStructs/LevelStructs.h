#pragma once
#include <glm/glm.hpp>
#include <string>
#include <vector>
#include "../../LevelEvents/LevelEventsStructs/LevelEventsStructs.h"
#include "../../Entity/EntityStructs/EntityStructs.h"

enum class TileType {
	Walkable = 0,
	Collision = 1,
	StairsUp = 2, 
	StairsLeft = 3,
	StairsRight = 4,
	StairsDown = 5,
	StairsAbove = 6
};

struct LevelTile {
	TileType tiletype;
	bool occupied = false;
	LevelEventTile levelEvent = {};
	EntityID eid = 0;
	bool shadow = false;
	bool rfl = false;
};

struct RawTile {
	glm::ivec3 pos;
	std::string tilemodel;
	TileType tiletype;
};

struct RawLevelMesh {
	glm::ivec3 pos;
	std::string modelName;
	std::string modelTexture;
	std::vector<glm::ivec3> occupiedpos;
	bool shad = false;
	std::string shadowName;
	std::vector<glm::ivec3> shadowPos;
};

struct RawEventTile {
	glm::ivec3 pos;
	LevelEventID id;
};

struct RawEntID {
	EntityID eid;
};

struct RawReflectFloor {
	float y;
	int tiley;
	std::vector<std::vector<glm::ivec2>> floorpos;
	std::vector<std::string> texnames;
};

struct RawOcced {
	glm::ivec3 pos;
};

struct RawAnimTile {
	glm::ivec3 pos;
	std::string tilemodel;
	TileType tiletype;
};