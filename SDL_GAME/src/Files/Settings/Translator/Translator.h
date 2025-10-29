#include <SDL3/SDL.h>
#include <string>
#pragma once
namespace SettingsComponent {
	class Translator {
	public:
		Translator(std::string character);
		Translator(Uint32 keyN);
		~Translator();

		bool error() const;

		Uint32 translateInt() const;
		std::string translateString() const;
	private:
		std::string character_;
		Uint32 keyN_;
	};
}