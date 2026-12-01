//
// Created by oliver on 30/11/26.
//

#ifndef GAMEPROGRAMMINGCPP_BGSPRITECOMPONENT_H
#define GAMEPROGRAMMINGCPP_BGSPRITECOMPONENT_H
#include <vector>

#include "SpriteComponent.h"
#include "Math.h"


class BGSpriteComponent : public SpriteComponent {
public:
    BGSpriteComponent(Actor* owner, int drawOrder = 10);
    void Update(float) override;
    void Draw(SDL_Renderer *renderer) override;
    void SetBGTextures(const std::vector<SDL_Texture*>& textures);
    void SetScreenSize(const Vector2& size) { mScreenSize = size; }
    void SetScrollSpeed(float speed) { mScrollSpeed = speed; }
    float GetScrollSpeed() const { return mScrollSpeed; }
private:
    struct BGTexture {
        SDL_Texture* mTexture;
        Vector2 mOffset;
    };
    std::vector<BGTexture> mBGTextures;
    Vector2 mScreenSize;
    float mScrollSpeed;
};


#endif //GAMEPROGRAMMINGCPP_BGSPRITECOMPONENT_H
