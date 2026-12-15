#include "Game.h"
#include <memory>
#include <algorithm>
#include "BGSpriteComponent.h"
#include "SpriteComponent.h"

Game::Game() : mWindow(nullptr),
               mRenderer(nullptr),
               mIsRunning(true),
               mDeltaTime(0.0f),
               mTicksCount(0.0f),
               Rectangle(Vector2{200, 60}) {
}

Game::~Game() {
    Shutdown();
}

bool Game::Initialize() {
    // Variavel para verificar se a inicializacao do sdl nao deu erro
    int sdlResult = SDL_Init(SDL_INIT_VIDEO);

    // Verificacao da inicializacao do sdl
    if (!sdlResult) {
        SDL_Log("Unable to initialize SDL: %s", SDL_GetError());
        return false;
    }

    // Inicializacao da janela
    mWindow = SDL_CreateWindow(
        "Game Programming in C++ (Chapter 2)",
        1024,
        768,
        0
    );

    // Verifica se a janela foi inicializada com sucesso
    if (!mWindow) {
        SDL_Log("Failed to create window: %s", SDL_GetError());
        return false;
    }

    // Inicializa o renderer
    mRenderer = SDL_CreateRenderer(
        mWindow,
        nullptr
    );

    // Verifica se o renderer foi bem inicializado
    if (!mRenderer) {
        SDL_Log("Failed to create renderer: %s", SDL_GetError());
        return false;
    }

    return true;
}

void Game::RunLoop() {
    // Se o mIsRunning for falso encerra o loop e o game finaliza
    while (mIsRunning) {
        ProcessInput();
        UpdateGame();
        GenerateOutput();
    }
}

void Game::Shutdown() {
    //Verifica se o renderer existe e o destroi primeiro por que e dependente da windown
    if (mRenderer) {
        SDL_DestroyRenderer(mRenderer);
    }
    // Verifica se a janela existe e destroi
    if (mWindow) {
        SDL_DestroyWindow(mWindow);
    }
    // Encera o SDL
    SDL_Quit();
}

void Game::ProcessInput() {
    // Recebe o proximo evento da fila do SDL, enquanto o processo esta ativo
    SDL_Event event;

    // Verifica o estado do teclado para identificar se alguma tecla foi precionada
    const bool *state = SDL_GetKeyboardState(nullptr);

    // Verifica se o evento de clicar em fechar a janela foi enviado se sim encerra o loop
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_EVENT_QUIT:
                mIsRunning = false;
                break;
            default: ;
        }
    }

    // Verifica se a tecla esc foi precionada e encerra o loop
    if (state[SDL_SCANCODE_ESCAPE]) {
        mIsRunning = false;
    }
}

void Game::UpdateGame() {
    SDL_Log("Tickes %li", SDL_GetTicks());

    // Atualizo delta time para ser a diferenca da ultima atualizacao convertida para segundos
    mDeltaTime = (SDL_GetTicks() - mTicksCount) / 1000.0f;
    SDL_Log("DeltaTime %f", mDeltaTime);

    Rectangle.SetPosition(Vector2{Rectangle.GetPosition().x + mDeltaTime, Rectangle.GetPosition().y});

    // Atualizo o ticks para conter o ultimo valor e poder fazer a diferenca no proximo loop
    mTicksCount = SDL_GetTicks();

    SDL_Log("DeltaTime %u", mTicksCount);

}

void Game::GenerateOutput() {
    // Define a cor que sera o background da tela
    SDL_SetRenderDrawColor(
        mRenderer,
        100,
        0,
        150,
        200
    );

    // Limpa a tela e configura para a cor selecionada
    SDL_RenderClear(mRenderer);

    // Cria um retangulo
    SDL_FRect rect{
        .x = Rectangle.GetPosition().x,
        .y = Rectangle.GetPosition().y,
        .w = 120,
        .h = 60
    };

    // Define a cor do retangulo
    SDL_SetRenderDrawColor(
        mRenderer,
        255,
        255,
        255,
        255
    );

    // Desenha o retangulo
    SDL_RenderFillRect(mRenderer, &rect);

    // Troca entre os buffers e desenha o buffer que acabou de ser atualizado
    SDL_RenderPresent(mRenderer);
}
