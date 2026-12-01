#ifndef GAMEPROGRAMMINGCPP_CHAPTER02_GAME_H
#define GAMEPROGRAMMINGCPP_CHAPTER02_GAME_H

#include <iostream>
#include <unordered_map>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <vector>
#include "Actor.h"
#include "Ship.h"

class SpriteComponent;
class Actor;

class Game {
public:
    Game() = default;
    bool Initialize();
    void RunLoop();
    void Shutdown();

    void AddActor(Actor *actor);
    void RemoveActor(Actor *actor);

    void AddSprite(SpriteComponent* sprite);
    void RemoveSprite(SpriteComponent* sprite);

    SDL_Texture* GetTexture(const std::string& fileName);

    Actor* character{};
private:
    void ProcessInput();
    void UpdateGame();
    void GenerateOutput();
    void LoadData();
    void UnloadData();

    SDL_Window *mWindow{nullptr};
    SDL_Renderer *mRenderer{nullptr};
    bool mIsRunning{true};
    Uint32 mTicksCount{0};
    bool mUpdatingActors{false};

    std::vector<Actor *> mActors;
    std::vector<Actor *> mPendingActors;

    std::vector <SpriteComponent*> mSprites;

    std::unordered_map<std::string, SDL_Texture*> mTextures;

    Ship* mShip;
};

#endif // GAMEPROGRAMMINGCPP_CHAPTER02_GAME_H