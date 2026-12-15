#include "Game.h"
#include <iostream>
#include "Actor.h"

int main() {
    Game game;
    const bool init = game.Initialize();
    if (init) {
        game.RunLoop();
    }

    // init retorna 1 quando e sucesso e 0 quando falha
    // return espera o contrario 0 quando e sucesso e 1 quando falha
    return init ? 0 : 1;
}
