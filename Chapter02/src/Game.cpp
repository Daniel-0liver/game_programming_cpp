#include "Game.h"
#include <memory>
#include <algorithm>
#include "BGSpriteComponent.h"
#include "LifeTimeComponent.h"
#include "MoveComponent.h"
#include "SpriteComponent.h"

Game::Game() : mWindow(nullptr),
               mRenderer(nullptr),
               mIsRunning(true),
               mDeltaTime(0.0f),
               mTicksCount(0),
               mFpsCount(0.0f),
               mElapsedTime(0.0f),
               mIsUpdating(false) {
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

    auto rectangleA = std::make_unique<Actor>(Vector2{100, 100}, this);
    auto rectangleB = std::make_unique<Actor>(Vector2{300, 100}, this);
    auto rectangleC = std::make_unique<Actor>(Vector2{500, 100}, this);
    auto background = std::make_unique<Actor>(Vector2{512, 384}, this);
    // Cria um componente de movimentacao
    auto moveComponentA = std::make_unique<MoveComponent>(rectangleA.get(), Vector2{40, 0});
    auto moveComponentB = std::make_unique<MoveComponent>(rectangleB.get(), Vector2{0, 80});
    auto lifeTimeA = std::make_unique<LifeTimeComponent>(rectangleA.get(), 5);
    auto spriteComponentA = std::make_unique<SpriteComponent>(rectangleA.get());
    auto spriteComponentB = std::make_unique<SpriteComponent>(rectangleB.get());
    auto spriteComponentC = std::make_unique<SpriteComponent>(rectangleC.get());
    auto bgSpriteComponent = std::make_unique<SpriteComponent>(background.get(), 50);

    spriteComponentA->SetTexture(GetTexture("assets/Ship01.png"));
    spriteComponentB->SetTexture(GetTexture("assets/Enemy01.png"));
    spriteComponentC->SetTexture(GetTexture("assets/Character01.png"));
    bgSpriteComponent->SetTexture(GetTexture("assets/Farback01.png"));

    // Adiciona o componente criado no ator rectangle
    rectangleA->AddComponent(std::move(moveComponentA));
    rectangleA->AddComponent(std::move(lifeTimeA));
    rectangleA->AddComponent(std::move(spriteComponentA));
    rectangleA->SetScale(0.5);
    rectangleB->AddComponent(std::move(moveComponentB));
    rectangleB->AddComponent(std::move(spriteComponentB));
    rectangleC->AddComponent(std::move(spriteComponentC));
    rectangleC->SetScale(2);
    background->AddComponent(std::move(bgSpriteComponent));

    this->AddActor(std::move(rectangleA));
    this->AddActor(std::move(rectangleB));
    this->AddActor(std::move(rectangleC));
    this->AddActor(std::move(background));

    return true;
}

void Game::RunLoop() {
    // Inicia o contador de ticks para que ele tenha o valor correto na primeira atualizacao
    mTicksCount = SDL_GetTicks();

    // Se o mIsRunning for falso encerra o loop e o game finaliza
    while (mIsRunning) {
        ProcessInput();
        UpdateGame();
        GenerateOutput();
    }
}

void Game::Shutdown() {
    // Limpa os atores
    mPendingActors.clear();
    mActors.clear();
    // Limpa o mapa de texturas
    mTextures.clear();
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
    // O loop fica preso no while ate passar o tempo esperado
    while (!(SDL_GetTicks() >= mTicksCount + 16)) {
    }

    // Salvo o tempo atual em uma variavel local para não perder o tempo que passar e ser mais preciso.
    Uint64 ticks = SDL_GetTicks();

    // Atualizo delta time para ser a diferenca da última atualizacao convertida para segundos
    mDeltaTime = (ticks - mTicksCount) / 1000.0f;

    // O tempo e atualizado baseado no delta time que ja foi convertido para segundos
    mElapsedTime += mDeltaTime;

    // Incrementa o fps
    mFpsCount++;

    // Verifica se ja passou mais de um segundo e calculo quantos frames passaram.
    if (mElapsedTime >= 1.0f) {
        float fps = static_cast<float>(mFpsCount) / mElapsedTime;
        SDL_Log("FPS: %f", fps);
        mElapsedTime = 0;
        mFpsCount = 0;
    }
    // Faco um ajuste no deltatime para casos onde a atualizacao demore mais de 0.05 segundos
    // Dessa forma não vai ter saltos grandes
    if (mDeltaTime > 0.05f) {
        mDeltaTime = 0.05f;
    }

    // Atualizo todos os atores do jogo, passando o delta time para que eles atualizem seus componentes
    mIsUpdating = true;
    for (const auto &actor: mActors) {
        actor->Update(mDeltaTime);
    }
    mIsUpdating = false;

    // Remove todos os atores que estao mortos
    std::erase_if(mActors, [](const std::unique_ptr<Actor> &actor) {
            return actor->GetState() == State::Dead;
        }
    );

    for (auto& actor : mPendingActors) {
        AddActor(std::move(actor));
    }

    mPendingActors.clear();

    // Atualizo o ticks para conter o último valor e poder fazer a diferenca no proximo loop
    mTicksCount = ticks;
}

void Game::GenerateOutput() {
    // Limpa a tela e configura para a cor selecionada
    SDL_RenderClear(mRenderer);

    // Desenha todos os ‘sprites’ na tela
    for (const auto &sprite: mSprites) {
        sprite->Draw(mRenderer);
    }

    // Troca entre os ‘buffers’ e desenha o ‘buffer’ que acabou de ser atualizado
    SDL_RenderPresent(mRenderer);
}

void Game::AddActor(std::unique_ptr<Actor> actor) {
    // Se não estiver a atualizar, adiciona o ator diretamente na lista de atores
    // Caso contrário, adiciona na lista de atores pendentes para serem adicionados depois
    if (!mIsUpdating)
        mActors.push_back(std::move(actor));
    else
        mPendingActors.push_back(std::move(actor));
}

SDL_Texture *Game::GetTexture(const std::string &path) {
    // Pesquisa se o caminho passado ja esta foi carregado no mTextures
    auto iterator = mTextures.find(path);
    // Find retorna end(), caso nao tenha encontrado
    if (iterator == mTextures.end()) {
        // Tento carregar a textura
        auto texture = IMG_LoadTexture(mRenderer, path.c_str());
        // Caso retorn null retorno mensagem de erro e retorno null
        if (texture == nullptr) {
            SDL_Log("Failed to load texture %s: %s", path.c_str(), SDL_GetError());
            return nullptr;
        }
        // Passo a texture a forma do unique_ptr lidar com o destrutor personalizado
        TexturePtr texturePtr(texture, SDL_DestroyTexture);
        // Salvo a textura no mTexture.
        // Atualizo o iterator para retornar a textura que foi adicionada.
        iterator = mTextures.emplace(path, std::move(texturePtr)).first;
    }
    // Retorno a textura.
    return iterator->second.get();
}

void Game::AddSprite(SpriteComponent *sprite) {
    auto iterator = mSprites.begin();
    for (; iterator != mSprites.end(); ++iterator) {
        if (sprite->GetDrawOrder() < (*iterator)->GetDrawOrder()) {
            break;
        }
    }
    mSprites.insert(iterator, sprite);
}

void Game::RemoveSprite(SpriteComponent *sprite) {
    std::erase(mSprites, sprite);
}
