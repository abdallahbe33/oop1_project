#include "EraseGuardGift.h"

EraseGuardGift::EraseGuardGift(float x, float y, float size_x, float size_y)
    : Gift(x, y, size_x, size_y) {
    setObjTexture(GIFT);
}

Collision_Effect EraseGuardGift::handleCollision(BoomberMan& other) {
    gotDestroyed();
    return Collision_Effect::ERASE_GUARD;
}