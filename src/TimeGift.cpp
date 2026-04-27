#include"TimeGift.h"

TimeGift::TimeGift(float x, float y, float size_x, float size_y)
    : Gift(x, y, size_x, size_y) {
    setObjTexture(GIFT);
}
Collision_Effect TimeGift::handleCollision(BoomberMan& other) {
    gotDestroyed();
    return Collision_Effect::ADD_TIME;
}