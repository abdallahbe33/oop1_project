#include "LifeGift.h"

LifeGift::LifeGift(float x, float y, float size_x, float size_y)
    : Gift(x, y, size_x, size_y) {
    setObjTexture(GIFT);
}

Collision_Effect LifeGift::handleCollision(BoomberMan& other) {
    gotDestroyed();
    return Collision_Effect::ADD_LIFE;
}
