//
// Created by oliver on 07/11/26.
//

#include "Component.h"
#include "Actor.h"

Component::Component(Actor *actor, int updateOrder)
    : mActor(actor), updateOrder(updateOrder) {
    mActor->AddComponent(this);
}

Component::~Component() {
    mActor->RemoveComponent(this);
}

int Component::GetUpdateOrder() const {
    return updateOrder;
}
