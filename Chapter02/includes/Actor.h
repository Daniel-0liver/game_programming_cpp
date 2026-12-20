#ifndef GAMEPROGRAMMINGCPP_ACTOR_H
#define GAMEPROGRAMMINGCPP_ACTOR_H

#include <Math.h>
#include <memory>
#include <vector>

#include "Component.h"

class Actor {
private:
    // Guarda a posicao x e y do ator
    Vector2 mPosition;

    // Guarda os componente utilizando um unique_ptr para que ele cuide da limpeza da memoria.
    std::vector<std::unique_ptr<Component>> mComponents;
public:
    Actor(Vector2 position);
    ~Actor() = default;

    // retorna uma copia da posicao
    Vector2 GetPosition() const;

    // muda a posicao para o valor passado como parametro
    void SetPosition(Vector2 position);

    // Funcao para adicionar o componente no mComponents
    void AddComponent(std::unique_ptr<Component> component);

    // Atualiza todos os componentes
    void Update(float deltaTime);
};

#endif //GAMEPROGRAMMINGCPP_ACTOR_H
