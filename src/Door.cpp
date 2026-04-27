#include "Door.h"
Door::Door(float x, float y, float size_x, float size_y)
    : StaticObject(x, y, size_x, size_y) {
    setObjTexture(DOOR);
}
Collision_Effect Door::handleCollision(GameObject& other) {
    return other.handleCollision(*this);
}
Collision_Effect Door::handleCollision(BoomberMan&) {
    return Collision_Effect::WIN_LEVEL;
}
