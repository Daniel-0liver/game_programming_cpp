#ifndef GAMEPROGRAMMINGCPP_CHAPTER02_GAME_H
#define GAMEPROGRAMMINGCPP_CHAPTER02_GAME_H

#include <iostream>
#include <unordered_map>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <vector>
#include <memory>
#include <string>
#include "Actor.h"
#include "Ship.h"

class SpriteComponent;
// Unique pointer com um destructor personalizado para a textura
using TexturePtr = std::unique_ptr<SDL_Texture, decltype(&SDL_DestroyTexture)>;

class Game {
public:
    Game();
    ~Game();

    // Inicializa o que for preciso e retorna false se algo falhar.
    bool Initialize();

    // Loop principal para quando o usuario pede.
    void RunLoop();

    // Metodo para adicionar atores ao game
    void AddActor(std::unique_ptr<Actor> actor);

    // Retorna um ponteiro para a textura solicitada
    SDL_Texture* GetTexture(const std::string& path);

    // Metodo para adicionar um sprite ao mSprites
    void AddSprite(SpriteComponent* sprite);

    // Metodo para remover um sprite do mSprites.
    void RemoveSprite(SpriteComponent* sprite);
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

    // Representa o intervalo de tempo utilizado para atualizar a simulacao
    float mDeltaTime;

    // Responsavel por guardar o tempo real que passou desde a última atualizacao.
    Uint64 mTicksCount;

    // Guarda quantos frames passou desde o início da medicao.
    int mFpsCount;

    // Tempo que passou, usado para calcular o fps medio na medicao atual.
    float mElapsedTime;

    // Guarda todos os atores num vetor, precisa de ser um unique_ptr devido ao polimorfismo e object slicing.
    std::vector<std::unique_ptr<Actor>> mActors;

    // Guarda os atores adicionados a cena durante o período de atualizacao.
    std::vector<std::unique_ptr<Actor>> mPendingActors;

    // Boolean para controlar o período de atualizacao.
    bool mIsUpdating;

    // Map contento as texturas que seram usadas.
    std::unordered_map<std::string, TexturePtr> mTextures;

    // Vetor para guardas os componentes
    std::vector<SpriteComponent *> mSprites;
};

#endif // GAMEPROGRAMMINGCPP_CHAPTER02_GAME_H
