#ifndef GAMEPROGRAMMINGCPP_COMPONENT_H
#define GAMEPROGRAMMINGCPP_COMPONENT_H

class Actor;

class Component {
protected:
    Actor *mOwner;

public:
    virtual void Update(float deltaTime)  {}
    Component(Actor *actor);
    virtual ~Component() = default;
};

#endif //GAMEPROGRAMMINGCPP_COMPONENT_H
