#include "../Entity.h"
#pragma once
class EntityGrouping {
public:
	EntityGrouping();
	~EntityGrouping();

	void addEntity(Entity* ent);
	Entity* getEntity(EntityID id);
private:
	std::unordered_map<EntityID, Entity*> emap;
};