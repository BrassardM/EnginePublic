#include "Translator.h"

SettingsComponent::Translator::Translator(std::string character) : character_(character)
{
	keyN_ = SDL_GetKeyFromName(character.c_str());
}

SettingsComponent::Translator::Translator(Uint32 keyN) : keyN_(keyN)
{
	character_ = SDL_GetKeyName(keyN);
}

SettingsComponent::Translator::~Translator()
{

}

bool SettingsComponent::Translator::error() const
{
	return ((keyN_ == SDLK_UNKNOWN) || (character_ == ""));
}

Uint32 SettingsComponent::Translator::translateInt() const
{
	return keyN_;
}

std::string SettingsComponent::Translator::translateString() const
{
	return character_;
}
