#include "Entity.h"

Entity::Entity(EntityID _id, bool _walkInteractable, bool _selectInteractable) : id(_id), object(nullptr), walkInteractable(_walkInteractable), selectInteractable(_selectInteractable)
{
}

unsigned short Entity::getID() const
{
	return id;
}

WorldObjects* Entity::getObject()
{
	return object;
}

bool Entity::getWalkInteractable() const
{
	return walkInteractable;
}

bool Entity::getSelectInteractable() const
{
	return selectInteractable;
}
