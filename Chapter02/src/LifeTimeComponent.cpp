//
// Created by oliver on 21/12/26.
//

#include "LifeTimeComponent.h"

#include "Actor.h"

LifeTimeComponent::LifeTimeComponent(Actor *actor, float lifeTime) :
    Component(actor),
    mLifeTime(lifeTime)
{}

void LifeTimeComponent::Update(float deltaTime) {
    mLifeTime -= deltaTime;

    if (mLifeTime <= 0) {
        mOwner->SetState(State::Dead);
    }
}