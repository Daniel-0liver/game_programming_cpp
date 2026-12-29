//
// Created by oliver on 19/12/26.
//

#include "../includes/MoveComponent.h"

#include "Actor.h"

MoveComponent::MoveComponent(
    Actor *actor,
    Vector2 velocity,
    float angularVelocity,
    float forwardSpeed
    ) :
Component(actor),
mVelocity(velocity),
mAngularVelocity(angularVelocity),
mForwardSpeed(forwardSpeed)
{}

void MoveComponent::Update(float deltaTime) {
    mOwner->SetPosition(
        mOwner->GetPosition() + mVelocity * deltaTime
    );
    mOwner->SetRotation(
        mOwner->GetRotation() + mAngularVelocity * deltaTime
    );

}

float MoveComponent::GetForwardSpeed() const {
    return mForwardSpeed;
}

void MoveComponent::SetForwardSpeed(float forwardSpeed) {
    mForwardSpeed = forwardSpeed;
}
