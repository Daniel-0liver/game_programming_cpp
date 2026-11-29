//
// Created by oliver on 28/11/26.
//

#ifndef GAMEPROGRAMMINGCPP_SPRITECOMPONENT_H
#define GAMEPROGRAMMINGCPP_SPRITECOMPONENT_H

#include <SDL3/SDL.h>
#include "Component.h"


class SpriteComponent : public Component{
public:
    SpriteComponent(Actor* owner, int drawOrder = 100);
    ~SpriteComponent();
    virtual void Draw(SDL_Renderer* renderer);

    virtual void SetTexture(SDL_Texture* texture);

    int GetDrawnOrder() const { return mDrawOrder; }
    int GetTextWidth() const { return mTextWidth; }
    int GetTextHeight() const { return mTextHeight; }

protected:
    SDL_Texture* mTexture;
    int mDrawOrder;
    int mTextWidth;
    int mTextHeight;
};


#endif //GAMEPROGRAMMINGCPP_SPRITECOMPONENT_H
