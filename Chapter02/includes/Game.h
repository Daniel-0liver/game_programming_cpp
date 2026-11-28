#ifndef GAMEPROGRAMMINGCPP_CHAPTER02_GAME_H
#define GAMEPROGRAMMINGCPP_CHAPTER02_GAME_H

#include <SDL3/SDL.h>
#include <vector>
#include "Actor.h"

class Actor;

class Game {
public:
    Game();
    bool Initialize();
    void RunLoop();
    void Shutdown() const;

    void AddActor(Actor *actor);
    void RemoveActor(Actor *actor);
private:
    void ProcessInput();
    void UpdateGame();
    void GenerateOutput();

    SDL_Window *mWindow{nullptr};
    SDL_Renderer *mRenderer{nullptr};
    bool mIsRunning{true};
    Uint32 mTicksCount{0};
    bool mUpdatingActors{false};

    std::vector<Actor *> mActors;
    std::vector<Actor *> mPendingActors;
};

#endif // GAMEPROGRAMMINGCPP_CHAPTER02_GAME_H