//
// Created by oliver on 07/11/26.
//

#ifndef GAMEPROGRAMMINGCPP_COMPONENT_H
#define GAMEPROGRAMMINGCPP_COMPONENT_H

class Actor;

class Component {
protected:
    Actor *mActor;
    int updateOrder;
public:
    Component(Actor *actor, int updateOrder = 100);

    virtual ~Component() = default;

    int GetUpdateOrder() const;

    virtual void Update(float) {};
};

#endif //GAMEPROGRAMMINGCPP_COMPONENT_H
