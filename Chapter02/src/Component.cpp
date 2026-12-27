#include "Component.h"

#include <stdexcept>

Component::Component(Actor *actor) : mOwner(actor) {
    if (!actor) {
        throw std::invalid_argument("Component: Invalid actor");
    }
}
