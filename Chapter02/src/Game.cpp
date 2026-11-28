#include "Game.h"

#include <memory>
#include <algorithm>
#include <SDL3_image/SDL_image.h>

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

    return true;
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

    SDL_RenderPresent(mRenderer);
}

void Game::Shutdown() const {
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
