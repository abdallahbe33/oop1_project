#include "DrunkGuard.h"

DrunkGuard::DrunkGuard(float x, float y, float size_x, float size_y,float speed)
    : Guard(x, y, size_x, size_y, speed) {
    setObjTexture(Object::GUARD_DRUNK);
}

void DrunkGuard::move(sf::Time deltaTime) {
    if (isFrozen()) {
        setObjTexture(Object::DRUNKGUARD_FEOZEN);
        return;
    }
    setObjTexture(Object::GUARD_DRUNK);
    setLastPos(getObjPosition());

    /*
     * draw a random number (1-30) if it hits 10
     * the guard draws another random drection
     */
    int switchD = rand() % 30;
    if (switchD == 10) {
        m_direction = DIRECTION(rand() % 4);
    }

    switch (m_direction) {
    case DIRECTION::UP:
        directionUp();
        break;
    case DIRECTION::RIGHT:
        directionRight();
        break;
    case DIRECTION::DOWN:
        directionDown();
        break;
    case DIRECTION::LEFT:
        directionLeft();
        break;

    default:
        break;
    }

    sf::Vector2f newPos =
        sf::Vector2f(getObjPosition() +
            getObjDirection() * getObjSpeed() * deltaTime.asSeconds());
    setObjPosition(newPos);
}
