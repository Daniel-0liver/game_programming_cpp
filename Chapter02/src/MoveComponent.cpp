//
// Created by oliver on 19/12/26.
//

#include "../includes/MoveComponent.h"

#include "Actor.h"

MoveComponent::MoveComponent(Actor *actor, Vector2 velocity)
: Component(actor), mVelocity(velocity) {}

void MoveComponent::Update(float deltaTime) {
    mOwner->SetPosition(
        mOwner->GetPosition() + mVelocity * deltaTime
    );
}
