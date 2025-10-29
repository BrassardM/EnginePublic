#include <SDL3\SDL.h>
#pragma once
namespace EventHandlerComponent {
	class Key {
	public:
		Key(const Uint32& key = 0);
		~Key();
		Key(const Key& other);

		bool checkKey(const SDL_KeyboardEvent& e);
		void changeKey(const Uint32& key);

		bool operator==(Uint32 key);
		Uint32 operator*() const;

	private:
		Uint32 key_;
	};
}