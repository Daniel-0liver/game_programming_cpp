#ifndef GAMEPROGRAMMINGCPP_ACTOR_H
#define GAMEPROGRAMMINGCPP_ACTOR_H

#include <Math.h>
#include <memory>
#include <vector>

#include "Component.h"

class Game;

enum class State {
    Active,
    Paused,
    Dead
};

class Actor {
private:
    // Guarda a posicao x e y do ator
    Vector2 mPosition;

    // Guarda um ponteiro nao proprietario do game para que os componente possam usar
    Game* mGame;

    // Guarda o estado atual do ator
    State mState;

    // Guarda os componentes utilizando um unique_ptr para que ele cuide da limpeza da memoria.
    std::vector<std::unique_ptr<Component>> mComponents;

    // Escala do ator, 1.0f e o tamanho original
    float mScale;

    // Rotacao do ator em radianos
    float mRotation;
public:
    Actor(Vector2 position, Game* game);
    ~Actor() = default;

    // retorna uma copia da posicao
    Vector2 GetPosition() const;

    // muda a posicao para o valor passado como parametro
    void SetPosition(Vector2 position);

    // Funcao para adicionar o componente no mComponents
    void AddComponent(std::unique_ptr<Component> component);

    // Atualiza todos os componentes
    void Update(float deltaTime) const;

    // Permite consultar o estado atual.
    State GetState() const;

    // Permite alterar o valor do estado
    void SetState(State state);

    // Retorna o endereco do game
    Game* GetGame() const;

    // Permite consultar a escala do ator
    float GetScale() const;

    // Permite alterar a escala do ator
    void SetScale(float scale);

    // Retorna a rotacao
    float GetRotation() const;

    // Permite alterar a rotacao do ator
    void SetRotation(float rotation);

    // Retorna a direcao que esta apontando
    Vector2 GetForward() const;
};

#endif //GAMEPROGRAMMINGCPP_ACTOR_H
