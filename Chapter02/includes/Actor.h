#ifndef GAMEPROGRAMMINGCPP_ACTOR_H
#define GAMEPROGRAMMINGCPP_ACTOR_H

#include <vector>
#include <Math.h>
#include <algorithm>
#include "Component.h"

class Actor {
private:
    // Guarda a posicao x e y do ator
    Vector2 mPosition;

public:
    Actor(Vector2 position);
    ~Actor() = default;

    // retorna uma copia da posicao
    Vector2 GetPosition() const;

    // muda a posicao para o valor passado como parametro
    void SetPosition(Vector2 position);
};

#endif //GAMEPROGRAMMINGCPP_ACTOR_H
