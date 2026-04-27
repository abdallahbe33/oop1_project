
#include "Guard.h"
#include "iostream"

Guard::Guard(float x, float y, float size_x, float size_y, float speed)
    : MovingObject(x, y, size_x, size_y, speed) {
    update_freeze(false);
}

Collision_Effect Guard::handleCollision(GameObject &other) {
    return other.handleCollision(*this);
}


Collision_Effect Guard::handleCollision(BoomberMan&)
{
    return Collision_Effect::BoomberMan_DIE; 
    
}
Collision_Effect Guard::handleCollision(Guard&) {
   // setObjPosition(getLastPos());
    return Collision_Effect::NO_EFFECT;;
}
Collision_Effect Guard::handleCollision(Wall&) {
    setObjPosition(getLastPos());
    return Collision_Effect::NO_EFFECT;;
}
Collision_Effect Guard::handleCollision(Rock&) {
    setObjPosition(getLastPos());
    return Collision_Effect::NO_EFFECT;;
}

Collision_Effect Guard::handleCollision(Door&) {
    setObjPosition(getLastPos());
    return Collision_Effect::NO_EFFECT;
}
Collision_Effect Guard::handleCollision(Gift&) {
    setObjPosition(getLastPos());
    return Collision_Effect::NO_EFFECT;
}
Collision_Effect Guard::handleCollision(Boom&) {
    gotDestroyed();
    return Collision_Effect::GUARD_DIE;
}
void Guard::setFreeze()
{
    is_frozen = true;
}