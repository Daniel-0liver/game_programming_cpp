#ifndef GAMEPROGRAMMINGCPP_SPRITECOMPONENT_H
#define GAMEPROGRAMMINGCPP_SPRITECOMPONENT_H

#include <SDL3/SDL.h>
#include "Component.h"

class SpriteComponent : public Component {
private:
    // Guarda a texture que sera usada
    SDL_Texture* mTexture;

    // Largura da textura
    float mTexWidth;

    // Altura da textura
    float mTexHeight;

public:
    SpriteComponent(Actor* actor);

    ~SpriteComponent() override;

    void SetTexture(SDL_Texture* texture);

    virtual void Draw(SDL_Renderer* renderer);
};

#endif //GAMEPROGRAMMINGCPP_SPRITECOMPONENT_H
