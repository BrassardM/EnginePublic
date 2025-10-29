#include "Key.h"

EventHandlerComponent::Key::Key(const Uint32& key)
: key_(key) 
{
}

EventHandlerComponent::Key::~Key()
{

}

EventHandlerComponent::Key::Key(const Key& other) : key_(other.key_)
{
}

bool EventHandlerComponent::Key::checkKey(const SDL_KeyboardEvent& e)
{
    return e.key == key_;
}

void EventHandlerComponent::Key::changeKey(const Uint32& key)
{
    key_ = key;
}

bool EventHandlerComponent::Key::operator==(Uint32 key)
{
    return key == key_;
}

Uint32 EventHandlerComponent::Key::operator*() const
{
    return key_;
}
