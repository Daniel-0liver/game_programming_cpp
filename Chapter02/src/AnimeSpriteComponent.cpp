//
// Created by oliver on 28/11/26.
//

#include "AnimeSpriteComponent.h"

AnimeSpriteComponent::AnimeSpriteComponent(Actor *owner, int drawOrder)
    : SpriteComponent(owner, drawOrder),
      mCurrFrame(0.0f),
      mAnimFPS(24.0f) {
}

void AnimeSpriteComponent::Update(float deltaTime) {
    SpriteComponent::Update(deltaTime);
    if (mAnimTextures.size() > 0) {
        mCurrFrame += mAnimFPS * deltaTime;
        while (mCurrFrame >= mAnimTextures.size()) {
            mCurrFrame -= mAnimTextures.size();
        }
        SetTexture(mAnimTextures[static_cast<int>(mCurrFrame)]);
    }
}

void AnimeSpriteComponent::SetAnimTextures(const std::vector<SDL_Texture *> &textures) {
    mAnimTextures = textures;
    if (!mAnimTextures.empty()) {
        mCurrFrame = 0.0f;
        SetTexture(mAnimTextures[0]);
    }
}
