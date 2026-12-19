//
// Created by oliver on 19/12/26.
//

#ifndef GAMEPROGRAMMINGCPP_MOVECOMPONENT_H
#define GAMEPROGRAMMINGCPP_MOVECOMPONENT_H
#include "Component.h"
#include "Math.h"


class MoveComponent : public Component {
private:
    Vector2 mVelocity;

public:
    MoveComponent(Actor *actor, Vector2 velocity);
    void Update(float deltaTime) override;
};


#endif //GAMEPROGRAMMINGCPP_MOVECOMPONENT_H