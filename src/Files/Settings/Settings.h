#pragma once
#include "..\FileExtractor\FileExtractor.h"
#include "..\..\Control\EventHandler\Key\Key.h"
#include "..\..\Constants.h"
class Settings : public FileExtractor {
public:
	Settings();
	~Settings();
	EventHandlerComponent::Key operator[](int index) const;
	EventHandlerComponent::Key* operator*();

	void save(EventHandlerComponent::Key, int index);

private:
	void saveEmpty();
	bool checkValidFile();
	
	EventHandlerComponent::Key keys[NINPUTS];
};