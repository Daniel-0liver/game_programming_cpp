#include "Game.h"

#include <memory>
#include <algorithm>
#include <SDL3_image/SDL_image.h>

#include "BGSpriteComponent.h"
#include "SpriteComponent.h"

class BGSpriteComponent;

bool Game::Initialize() {
    int sdlResult = SDL_Init(SDL_INIT_VIDEO);

    if (!sdlResult) {
        SDL_Log("Unable to initialize SDL: %s", SDL_GetError());
        return false;
    }

    mWindow = SDL_CreateWindow(
        "Chapter 02",
        1024,
        768,
        0
    );

    mRenderer = SDL_CreateRenderer(
        mWindow,
        nullptr
    );

    if (!mRenderer) {
        SDL_Log("Failed to create renderer: %s", SDL_GetError());
        return false;
    }

    if (!mWindow) {
        SDL_Log("Failed to create window: %s", SDL_GetError());
        return false;
    }

    LoadData();

    return true;
}

void Game::LoadData() {
    // Create player's ship
    mShip = new Ship(this);
    mShip->SetPosition(Vector2(100.0f, 384.0f));
    mShip->SetScale(1.5f);

    // Create actor for the background (this doesn't need a subclass)
    Actor* temp = new Actor(this);
    temp->SetPosition(Vector2(512.0f, 384.0f));
    // Create the "far back" background
    BGSpriteComponent* bg = new BGSpriteComponent(temp);
    bg->SetScreenSize(Vector2(1024.0f, 768.0f));
    std::vector<SDL_Texture*> bgtexs = {
        GetTexture("assets/Farback01.png"),
        GetTexture("assets/Farback02.png")
    };
    bg->SetBGTextures(bgtexs);
    bg->SetScrollSpeed(-100.0f);
    // Create the closer background
    bg = new BGSpriteComponent(temp, 50);
    bg->SetScreenSize(Vector2(1024.0f, 768.0f));
    bgtexs = {
        GetTexture("assets/Stars.png"),
        GetTexture("assets/Stars.png")
    };
    bg->SetBGTextures(bgtexs);
    bg->SetScrollSpeed(-200.0f);
}

void Game::RunLoop() {
    while (mIsRunning) {
        ProcessInput();
        UpdateGame();
        GenerateOutput();
    }
}

void Game::ProcessInput() {
    SDL_Event event;
    const bool *state = SDL_GetKeyboardState(nullptr);

    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_EVENT_QUIT:
                mIsRunning = false;
                break;
            default: ;
        }
    }

    if (state[SDL_SCANCODE_ESCAPE]) {
        mIsRunning = false;
    }

    mShip->ProcessKeyboard(state);
}

void Game::UpdateGame() {
    while (SDL_GetTicks() < mTicksCount + 16) {}

    float deltaTime = static_cast<float>(SDL_GetTicks() - mTicksCount) / 1000.0f;

    if (deltaTime > 0.05f) {
        deltaTime = 0.05f;
    }
    mTicksCount = SDL_GetTicks();

    // Update Actors
    mUpdatingActors = true;
    for (auto actor : mActors) {
        actor->Update(deltaTime);
    }
    mUpdatingActors = false;

    // Move pending actors to mActos
    for (auto pending : mPendingActors) {
        mActors.emplace_back(pending);
    }
    mPendingActors.clear();

    // Remove dead actors
    std::vector<Actor *> deadActors;
    for (auto actor : mActors) {
        if (actor->GetState() == Actor::EDead) {
            deadActors.emplace_back(actor);
        }
    }

    for (auto deadActor : deadActors) {
        delete deadActor;
    }
}

void Game::GenerateOutput() {
    SDL_SetRenderDrawColor(mRenderer, 24, 27, 34, 255);
    SDL_RenderClear(mRenderer);

    for (auto sprite : mSprites) {
        sprite->Draw(mRenderer);
    }

    SDL_RenderPresent(mRenderer);
}

void Game::UnloadData()
{
    // Delete actors
    // Because ~Actor calls RemoveActor, have to use a different style loop
    while (!mActors.empty())
    {
        delete mActors.back();
    }

    // Destroy textures
    for (const auto& i : mTextures)
    {
        SDL_DestroyTexture(i.second);
    }
    mTextures.clear();
}

void Game::Shutdown() {
    UnloadData();
    if (mRenderer) {
        SDL_DestroyRenderer(mRenderer);
    }
    if (mWindow) {
        SDL_DestroyWindow(mWindow);
    }
    SDL_Quit();
}

void Game::AddActor(Actor *actor) {
    if (!mUpdatingActors) {
        mActors.emplace_back(actor);
    } else {
        mPendingActors.emplace_back(actor);
    }
}

void Game::RemoveActor(Actor *actor) {
    auto iter = std::ranges::find(
        mPendingActors,
        actor
    );
    if (iter != mPendingActors.end()) {
        std::ranges::iter_swap(iter, mPendingActors.end() - 1);
        mPendingActors.pop_back();
    }

    iter = std::ranges::find(
        mActors,
        actor
    );
    if (iter != mActors.end()) {
        std::ranges::iter_swap(iter, mActors.end() - 1);
        mActors.pop_back();
    }
}

void Game::AddSprite(SpriteComponent *sprite) {
    auto iter = mSprites.begin();
    for (; iter != mSprites.end(); ++iter) {
        if (sprite->GetDrawnOrder() < (*iter)->GetDrawnOrder()) {
            break;
        }
    }
    mSprites.insert(iter, sprite);
}

void Game::RemoveSprite(SpriteComponent *sprite) {
    auto iter = std::ranges::find(
        mSprites,
        sprite
    );
    if (iter != mSprites.end()) {
        std::ranges::iter_swap(iter, mSprites.end() - 1);
        mSprites.pop_back();
    }
}

SDL_Texture *Game::GetTexture(const std::string &fileName) {
    SDL_Texture *tex = nullptr;
    auto iter = mTextures.find(fileName);
    if (iter != mTextures.end()) {
        tex = iter->second;
    } else {
        SDL_Surface *surf = IMG_Load(fileName.c_str());
        if (!surf) {
            SDL_Log("Failed to load texture file %s", fileName.c_str());
            return nullptr;
        }

        tex = SDL_CreateTextureFromSurface(mRenderer, surf);
        SDL_DestroySurface(surf);
        if (!tex) {
            SDL_Log("Failed to convert surface to texture for %s", fileName.c_str());
            return nullptr;
        }

        mTextures.emplace(fileName.c_str(), tex);
    }
    return tex;
}