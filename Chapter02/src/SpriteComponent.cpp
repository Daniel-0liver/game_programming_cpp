#include "SpriteComponent.h"
#include "Actor.h"
#include "Game.h"
#include <stdexcept>

SpriteComponent::SpriteComponent(Actor *actor) :
    Component(actor),
    mTexture(nullptr),
    mTexWidth(0.0f),
    mTexHeight(0.0f) {
    if (!actor->GetGame()) {
        throw std::invalid_argument("SpriteComponent: Invalid Game");
    }
    actor->GetGame()->AddSprite(this);
}

SpriteComponent::~SpriteComponent() {
    mOwner->GetGame()->RemoveSprite(this);
}

void SpriteComponent::SetTexture(SDL_Texture *texture) {
    bool getTexture;
    float texWidth;
    float texHeight;

    if (!texture) {
        mTexture = nullptr;
        mTexHeight = 0.0f;
        mTexWidth = 0.0f;
        return;
    }

    getTexture = SDL_GetTextureSize(texture, &texWidth, &texHeight);
    if (!getTexture) {
        throw std::runtime_error(std::string("SpriteComponent: ") + SDL_GetError());
    }

    mTexture = texture;
    mTexWidth = texWidth;
    mTexHeight = texHeight;
}

void SpriteComponent::Draw(SDL_Renderer *renderer) {
    if (!mTexture) {
        return;
    }
    const Vector2 actorPosition = mOwner->GetPosition();
    const float xPosition = actorPosition.x - (mTexWidth / 2);
    const float yPosition = actorPosition.y - (mTexHeight / 2);
    const auto rect = SDL_FRect(xPosition, yPosition, mTexWidth, mTexHeight);
    bool isSuccess = SDL_RenderTexture(renderer, mTexture, nullptr, &rect);
    if (!isSuccess) {
        throw std::runtime_error(std::string("SpriteComponent: ") + SDL_GetError());
    }
}
