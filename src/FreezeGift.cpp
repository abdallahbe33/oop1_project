#include "FreezeGift.h"

FreezeGift::FreezeGift(float x, float y, float size_x, float size_y)
    : Gift(x, y, size_x, size_y) {
    setObjTexture(GIFT);
}

Collision_Effect FreezeGift::handleCollision(BoomberMan& ) {
    gotDestroyed();
    return Collision_Effect::FREEZE_GUARDS;
}