#include "Game.h"
#include <iostream>
#include "Actor.h"

int main() {
    Game game;
    const bool init = game.Initialize();
    if (init) {
        game.RunLoop();
    }
    game.Shutdown();
    return init;
}
