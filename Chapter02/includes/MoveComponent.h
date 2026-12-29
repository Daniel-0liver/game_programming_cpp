//
// Created by oliver on 19/12/26.
//

#ifndef GAMEPROGRAMMINGCPP_MOVECOMPONENT_H
#define GAMEPROGRAMMINGCPP_MOVECOMPONENT_H
#include "Component.h"
#include "Math.h"


class MoveComponent : public Component {
private:
    // Guarda a velocidade do ator
    Vector2 mVelocity;

    // Guarda a velocidade angular do ator
    float mAngularVelocity;

    // Velocidade baseada na direcao que o ator esta apontando.
    float mForwardSpeed;
public:
    // Recebe o ator, velocidade, velocidade angular em radianos por segundo,
    // e velocidade baseada na direcao que o ator esta apontando no construtor
    MoveComponent(
        Actor *actor,
        Vector2 velocity,
        float angularVelocity = 0.0f,
        float forwardSpeed = 0.0f
    );

    // Atualiza a posicao do ator baseado na velocidade e velocidade angular
    void Update(float deltaTime) override;

    // Retorna a velocidade baseada na direcao que o ator esta apontando
    float GetForwardSpeed() const;

    // Altera a velocidade baseada na direcao que o ator esta apontando
    void SetForwardSpeed(float forwardSpeed);
};


#endif //GAMEPROGRAMMINGCPP_MOVECOMPONENT_H