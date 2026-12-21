//
// Created by oliver on 21/12/26.
//

#ifndef GAMEPROGRAMMINGCPP_LIFETIMECOMPONENT_H
#define GAMEPROGRAMMINGCPP_LIFETIMECOMPONENT_H
#include "Component.h"


class LifeTimeComponent : public Component{
private:
    // Guarda o tempo de vida
    float mLifeTime;

public:
    // Recebe o ator dono e o tempo de vida no construtor
    LifeTimeComponent(Actor *actor, float lifeTime);

    void Update(float deltaTime) override;
};


#endif //GAMEPROGRAMMINGCPP_LIFETIMECOMPONENT_H