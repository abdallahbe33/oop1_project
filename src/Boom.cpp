#include "Boom.h"
#include <iostream>
Boom::Boom(float x, float y, float size_x, float size_y,sf::Time timer,bool status)
    : StaticObject(x, y, size_x, size_y) ,  m_explusionTime( timer + sf::seconds(Timer) )
,m_expluded(status){
    setObjTexture(BOOM);
}
Boom ::Boom(float x, float y, float size_x, float size_y, bool status)
    : StaticObject(x, y, size_x, size_y),m_expluded(status)
{
    setObjTexture(EXPLOSION);
}
bool Boom ::explusionTime(sf::Time currentTime)
{
    if (m_explusionTime - currentTime <= sf::seconds(0))
    {
        //m_expluded = true;
        gotDestroyed();
        return true;
    }
    return false;
}

bool Boom::expluded()const
{
    return m_expluded;
}

Collision_Effect Boom::handleCollision(GameObject& other) {
    return other.handleCollision(*this);
}
Collision_Effect Boom::handleCollision(BoomberMan&) {
    return Collision_Effect::BoomberMan_DIE;
}

Collision_Effect Boom::handleCollision(Guard&) {
    return Collision_Effect::GUARD_DIE;
}

Collision_Effect Boom::handleCollision(Rock& other) {
    return Collision_Effect::ROCK_DISTROYED;
}

Collision_Effect Boom::handleCollision(Gift& other) {
    return Collision_Effect::GIFT_DISTROYED;
}
