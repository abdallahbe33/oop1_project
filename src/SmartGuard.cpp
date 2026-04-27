#include "SmartGuard.h"

SmartGuard::SmartGuard(float x, float y, float size_x, float size_y,
    float speed)
    : Guard(x, y, size_x, size_y, speed) {
    setObjTexture(Object::GUARD_SMART);
}


/*
* this a simple bfs algorithm for the smart demon to follow the guard.
* if the guard is on the left the demon goes to the left until it's parallel to it
* if it's on the right it moves to the left and so on
*/
void SmartGuard::move(sf::Time deltaTime) {
    if (isFrozen()) {
        setObjTexture(Object::SMARTGUARD_FROZEN);
        return;
    }

    setObjTexture(Object::GUARD_SMART);
    setLastPos(getObjPosition());

    if (10 <= (getBoomberManPos().x - getObjPosition().x)) {
        directionRight();

    }
    else if (10 <= (getObjPosition().x - getBoomberManPos().x)) {
        directionLeft();
    }

    if (10 <= (getBoomberManPos().y - getObjPosition().y)) {
        directionDown();
    }
    if (10 <= (getObjPosition().y - getBoomberManPos().y)) {
        directionUp();
    }
    sf::Vector2f newPos =
        sf::Vector2f(getObjPosition() +
            getObjDirection() * getObjSpeed() * deltaTime.asSeconds());
    setObjPosition(newPos);
}
