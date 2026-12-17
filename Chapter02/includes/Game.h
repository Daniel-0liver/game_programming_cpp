#ifndef GAMEPROGRAMMINGCPP_CHAPTER02_GAME_H
#define GAMEPROGRAMMINGCPP_CHAPTER02_GAME_H

#include <iostream>
#include <unordered_map>
#include <SDL3/SDL.h>
#include <vector>
#include "Actor.h"
#include "Ship.h"

class Game {
public:
    Game();
    ~Game();

    // Inicializa o que for preciso e retorna false se algo falhar.
    bool Initialize();

    // Loop principal para quando o usuario pede.
    void RunLoop();

private:
    // Libera a memoria
    void Shutdown();

    // Processa informacoes do jogo (ex: teclado, mouse, etc...)

    void ProcessInput();

    // Atualiza o jogo, baseado no que foi processado e atualiza os objetos.
    void UpdateGame();

    // Desenha a cena baseado no que foi atualizado no ProcessInput e UpdateGame.
    void GenerateOutput();

    // Sdl window guarda um ponteiro para a janela que e inicializada
    SDL_Window *mWindow;

    // Sdl renderer guarda um ponteiro para o renderer que e inicializado,
    // e responsavel por desenhar na janela
    SDL_Renderer *mRenderer;

    // Responsavel por manter o main loop rodando
    bool mIsRunning;
    float mDeltaTime;
    Uint64 mTicksCount;
    Actor Rectangle;
};

#endif // GAMEPROGRAMMINGCPP_CHAPTER02_GAME_H
