//
// Created by oliver on 19/12/26.
//

#include <assert.h>
#include <iostream>

#include "Actor.h"

int main() {
    Actor ator (Vector2{100, 50}, nullptr);

    assert(ator.GetPosition().x == 100);
    assert(ator.GetPosition().y == 50);
    std::cout << "[OK] O ator foi inicializado com a posicao correta." << std::endl;

    ator.SetPosition(Vector2{200, 80});
    assert(ator.GetPosition().x == 200);
    assert(ator.GetPosition().y == 80);
    std::cout << "[OK] O ator mudou de posicao corretamente." << std::endl;

    auto atorPosition = ator.GetPosition();
    atorPosition = Vector2{300, 120};
    assert(ator.GetPosition().x != atorPosition.x);
    assert(ator.GetPosition().y != atorPosition.y);
    std::cout << "[OK] A posicao do ator nao foi alterada por copia." << std::endl;
}
