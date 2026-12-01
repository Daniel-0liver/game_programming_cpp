//
// Created by oliver on 28/11/26.
//

#include "SpriteComponent.h"
#include "Actor.h"
#include "Game.h"

SpriteComponent::SpriteComponent(Actor *owner, int drawOrder)
    : Component(owner),
    mDrawOrder(drawOrder),
    mTexture(nullptr),
    mTextWidth(0),
    mTextHeight(0)
{
    mActor->GetGame()->AddSprite(this);
}

SpriteComponent::~SpriteComponent() {}

void SpriteComponent::Draw(SDL_Renderer *renderer) {
    if (mTexture) {
        SDL_FRect r;
        // Scale Width and Height
        r.w = static_cast<int>(mTextWidth * mActor->GetScale());
        r.h = static_cast<int>(mTextHeight * mActor->GetScale());

        // Center the rectangle
        r.x = static_cast<int>(mActor->GetPosition().x - r.w / 2);
        r.y = static_cast<int>(mActor->GetPosition().y - r.h / 2);

        // Draw
        SDL_RenderTextureRotated(
            renderer,
            mTexture,
            nullptr,
            &r,
            -Math::ToDegrees(mActor->GetRotation()),
            nullptr,
            SDL_FLIP_NONE
        );
    }
}

void SpriteComponent::SetTexture(SDL_Texture *texture) {
    mTexture = texture;
    float w = 0.0f;
    float h = 0.0f;
    if (SDL_GetTextureSize(texture, &w, &h)) {
        mTextWidth = static_cast<int>(w);
        mTextHeight = static_cast<int>(h);
    }
}
