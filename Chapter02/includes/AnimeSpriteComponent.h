//
// Created by oliver on 28/11/26.
//

#ifndef GAMEPROGRAMMINGCPP_ANIMESPRITECOMPONENT_H
#define GAMEPROGRAMMINGCPP_ANIMESPRITECOMPONENT_H
#include <vector>

#include "SpriteComponent.h"


class AnimeSpriteComponent : public SpriteComponent {
public:
    AnimeSpriteComponent(Actor* owner, int drawOrder = 100);
    void Update(float) override;
    void SetAnimTextures(const std::vector<SDL_Texture *>& Textures);
    float GetAnimFPS() const { return mAnimFPS; }
    float SetAnimTFPS(float fps) { mAnimFPS = fps; }
private:
    std::vector<SDL_Texture *> mAnimTextures;
    float mCurrFrame;
    float mAnimFPS;
};


#endif //GAMEPROGRAMMINGCPP_ANIMESPRITECOMPONENT_H
