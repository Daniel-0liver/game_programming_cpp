#include "Game.h"
#include <iostream>

#include "Actor.h"

int main(int argc, char* argv[]) {
    Game game;
    if (game.Initialize()) {
        game.RunLoop();
    }
    return 0;
}
