//
// Created by oliver on 30/11/26.
//

#ifndef GAMEPROGRAMMINGCPP_SHIP_H
#define GAMEPROGRAMMINGCPP_SHIP_H
#include "Actor.h"

class Ship : public Actor {
public:
    Ship(Game *game);

    void UpdateActor(float deltaTime) override;

    void ProcessKeyboard(const bool *state);

    float GetRightSpeed() const { return mRightSpeed; }
    float GetDownSpeed() const { return mDownSpeed; }

private:
    float mRightSpeed;
    float mDownSpeed;
};

#endif //GAMEPROGRAMMINGCPP_SHIP_H
