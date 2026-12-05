//
// Created by oliver on 30/11/26.
//

#include "Ship.h"

#include "AnimeSpriteComponent.h"
#include "Game.h"

Ship::Ship(Game* game)
    :Actor(game)
    ,mRightSpeed(0.0f)
    ,mDownSpeed(0.0f)
{
    // Create an animated sprite component
    auto* asc = new AnimeSpriteComponent(this);
    std::vector anims = {
        game->GetTexture("assets/Ship01.png"),
        game->GetTexture("assets/Ship02.png"),
        game->GetTexture("assets/Ship03.png"),
        game->GetTexture("assets/Ship04.png")
    };
    asc->SetAnimTextures(anims);
}

void Ship::UpdateActor(float deltaTime)
{
    Actor::UpdateActor(deltaTime);
    // Update position based on speeds and delta time
    Vector2 pos = GetPosition();
    pos.x += mRightSpeed * deltaTime;
    pos.y += mDownSpeed * deltaTime;
    // Restrict position to left half of screen
    if (pos.x < 35.0f)
    {
        pos.x = 35.0f;
    }
    else if (pos.x > 975.0f)
    {
        pos.x = 975.0f;
    }
    if (pos.y < 25.0f)
    {
        pos.y = 25.0f;
    }
    else if (pos.y > 743.0f)
    {
        pos.y = 743.0f;
    }
    SetPosition(pos);
}

void Ship::ProcessKeyboard(const bool* state)
{
    mRightSpeed = 0.0f;
    mDownSpeed = 0.0f;
    // right/left
    if (state[SDL_SCANCODE_D])
    {
        mRightSpeed += 250.0f;
    }
    if (state[SDL_SCANCODE_A])
    {
        mRightSpeed -= 250.0f;
    }
    // up/down
    if (state[SDL_SCANCODE_S])
    {
        mDownSpeed += 300.0f;
    }
    if (state[SDL_SCANCODE_W])
    {
        mDownSpeed -= 300.0f;
    }
}
