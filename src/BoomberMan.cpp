#include "BoomberMan.h"
//==========-PUBLICS-==============
BoomberMan::BoomberMan(float x, float y, float size_x, float size_y, float speed,
    int lives)
    : MovingObject(x + size_x / 2, y + size_y / 2, size_x, size_y, speed),
    m_lives(lives) {
    setObjTexture(BOOMBERMAN);
    setObjOrigin();
}

void BoomberMan::move(sf::Time deltaTime) {
    setLastPos(getObjPosition());

    //  input
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
        if (getObjPosition().y < 50.f) {
            setObjPosition(sf::Vector2f(getObjPosition().x, 950.f - getObjSize().y));
        }
        faceUp();
        directionUp();
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
        if (getObjPosition().y > 950.f + getObjSize().y) {
            setObjPosition(sf::Vector2f(getObjPosition().x, 50.f));
        }
        faceDown();
        directionDown();
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
        if (getObjPosition().x > 900) {
            setObjPosition(sf::Vector2f(0.f, getObjPosition().y));
        }
        faceRight();
        directionRight();
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
        if (getObjPosition().x < -getObjSize().x) {
            setObjPosition(sf::Vector2f(900.f - getObjSize().x, getObjPosition().y));
        }
       faceLeft();
        directionLeft();
    }
    else if (sf::Event::KeyReleased) {
        resetDirection();
    }

    sf::Vector2f newPos =
        sf::Vector2f(getObjPosition() +
            getObjDirection() * getObjSpeed() * deltaTime.asSeconds());
    setObjPosition(newPos);
    setBoomberManPos(getObjPosition());
}


int BoomberMan::getLives() const { return m_lives; }


//==========-HANDLE-COLLISIONS-================
Collision_Effect BoomberMan::handleCollision(GameObject& other) {
    return other.handleCollision(*this);
}

Collision_Effect BoomberMan::handleCollision(Guard&) {
    return Collision_Effect::BoomberMan_DIE;
}


Collision_Effect BoomberMan::handleCollision(Door&) {
    return Collision_Effect::WIN_LEVEL;
}
Collision_Effect BoomberMan::handleCollision(Rock&) {
    setObjPosition(getLastPos());
    return Collision_Effect::NO_EFFECT;
}
Collision_Effect BoomberMan::handleCollision(Wall&) {
    return Collision_Effect::NO_EFFECT;
}
Collision_Effect BoomberMan::handleCollision(Boom&) {
    return Collision_Effect::BoomberMan_DIE;
}

