#include "EntityGrouping.h"

EntityGrouping::EntityGrouping()
{
	emap[0] = nullptr;
}

EntityGrouping::~EntityGrouping()
{
	for (std::pair<EntityID, Entity*> e : emap) {
		delete e.second;
	}
}

void EntityGrouping::addEntity(Entity* ent)
{
	emap[ent->getID()] = ent;
}

Entity* EntityGrouping::getEntity(EntityID id)
{
	return emap[id];
}
