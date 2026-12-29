#include "Actor.h"
#include "Game.h"

Actor::Actor(Vector2 position, Game* game)
    :   mPosition(position),
        mGame(game),
        mState(State::Active),
        mScale(1.0f),
        mRotation(0.0f) {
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

void Actor::Update(const float deltaTime) const {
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

float Actor::GetScale() const {
    return mScale;
}

void Actor::SetScale(const float scale) {
    if (scale > 0) mScale = scale;
    else throw std::invalid_argument("Actor: Scale must be greater than 0");
}

float Actor::GetRotation() const {
    return mRotation;
}

void Actor::SetRotation(const float rotation) {
    float normalizedRotation = Math::Fmod(rotation, Math::TwoPi);
    if (normalizedRotation < 0.0f) {
        normalizedRotation += Math::TwoPi;
    }
    mRotation = normalizedRotation;
}

Vector2 Actor::GetForward() const {
    return Vector2{Math::Cos(mRotation), -Math::Sin(mRotation)};
}
