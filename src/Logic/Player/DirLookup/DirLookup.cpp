#include "DirLookup.h"

DirLookup::DirLookup()
{
}

DirLookup::~DirLookup()
{
}

glm::ivec3 DirLookup::dirLookup(const PlayerDir& pd)
{
	switch (pd) {
	case (PlayerDir::up):
		return { 0,0,1 };
	case (PlayerDir::down):
		return { 0,0,-1 };
	case (PlayerDir::left):
		return { 1,0,0 };
	case (PlayerDir::right):
		return { -1,0,0 };
	default :
		return {0,0,0};
	}
}

TileType DirLookup::getStairType(const PlayerDir& pd)
{
	switch (pd) {
	case (PlayerDir::up):
		return TileType::StairsUp;
	case (PlayerDir::down):
		return TileType::StairsDown;
	case (PlayerDir::left):
		return TileType::StairsLeft;
	case (PlayerDir::right):
		return TileType::StairsRight;
	default :
		return TileType::Collision;
	}
}

TileType DirLookup::getStairTypeDown(const PlayerDir& pd)
{
	switch (pd) {
	case (PlayerDir::up):
		return TileType::StairsDown;
	case (PlayerDir::down):
		return TileType::StairsUp;
	case (PlayerDir::left):
		return TileType::StairsRight;
	case (PlayerDir::right):
		return TileType::StairsLeft;
	default:
		return TileType::Collision;
	}
}

PlayerDir DirLookup::reverseLookup(const TileType& tt)
{
	switch (tt) {
	case (TileType::StairsDown):
		return PlayerDir::down;
	case (TileType::StairsUp):
		return PlayerDir::up;
	case (TileType::StairsRight):
		return PlayerDir::right;
	case (TileType::StairsLeft):
		return PlayerDir::left;
	default:
		return PlayerDir::ENDOFLOOP;
	}
	return PlayerDir::ENDOFLOOP;
}

int DirLookup::inverseFrame(const PlayerDir& pd)
{
	switch (pd) {
	case(PlayerDir::up): 
		return DE_DOWN;
	case(PlayerDir::down):
		return DE_UP;
	case(PlayerDir::right):
		return DE_LEFT;
	case(PlayerDir::left):
		return DE_RIGHT;
	default:
		return -1;
	}
}

bool DirLookup::isStairs(const TileType& tt)
{
	return (tt == TileType::StairsDown) || (tt == TileType::StairsUp) || (tt == TileType::StairsLeft) || (tt == TileType::StairsRight) || (tt == TileType::StairsAbove);
}
