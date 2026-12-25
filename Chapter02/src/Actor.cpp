#include "Actor.h"
#include "Game.h"

Actor::Actor(Vector2 position, Game* game)
    : mPosition(position),
      mGame(game),
      mState(State::Active) {
}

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
    if (mState == State::Active) {
        for (const auto &component: mComponents) {
            component->Update(deltaTime);
        }
    }
}

State Actor::GetState() const {
    return mState;
}

void Actor::SetState(State state) {
    mState = state;
}

Game *Actor::GetGame() const {
    return mGame;
}
