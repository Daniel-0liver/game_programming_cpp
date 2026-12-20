#include "Actor.h"
#include "Game.h"

Actor::Actor(Vector2 position) : mPosition(position) {}

Vector2 Actor::GetPosition() const {
    return mPosition;
}

void Actor::SetPosition(Vector2 position) {
    mPosition = position;
}

void Actor::AddComponent(std::unique_ptr<Component> component) {
    mComponents.push_back(std::move(component));
}

void Actor::Update(float deltaTime) {
    for (const auto& component : mComponents) {
        component->Update(deltaTime);
    }
}
