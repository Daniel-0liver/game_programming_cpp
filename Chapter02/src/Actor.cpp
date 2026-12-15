#include "Actor.h"
#include "Game.h"

Actor::Actor(Vector2 position) : mPosition(position) {}

Vector2 Actor::GetPosition() const {
    return mPosition;
}

void Actor::SetPosition(Vector2 position) {
    mPosition = position;
}
