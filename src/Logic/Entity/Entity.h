#include <glm/glm.hpp>
#include "../SceneHandler/Scene/Scene.h"
#include "../Level/Level.h"
#include "../Player/PlayerStructs/PlayerStructs.h"
#include "EntityStructs/EntityStructs.h"
#include "../Player/DirLookup/DirLookup.h"
#include "../LevelEvents/LevelEvents.h"
#include "../Logic/GameTextBox/GameTextBox.h"
#include "../Random/Random.h"

#pragma once

class Entity {
public:
	Entity(EntityID _id, bool _walkInteractable = false, bool _selectInteractable = true);
	virtual ~Entity() = default;

	//init visuals
	virtual void attachToScene(RenderQueue* rq, AudioQueue* aq) = 0;

	//init into scene
	virtual void initEntity(Level* lvl) = 0;

	//update during scene
	virtual void update(Level* lvl) = 0;


	//when interacted by player TRUE if can move after FALSE if cannot
	virtual bool interact(Level* lvl) = 0;
	

	//when reset after interaction
	virtual void reset(Level* lvl) = 0;


	EntityID getID() const;
	WorldObjects* getObject();
	bool getWalkInteractable() const;
	bool getSelectInteractable() const;
protected: 
	WorldObjects* object;
private : 
	EntityID id;

	bool walkInteractable;
	bool selectInteractable;
};