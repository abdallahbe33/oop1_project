#include"Wall.h"

Wall::Wall(float x, float y, float size_x, float size_y):StaticObject(x,y,size_x,size_y) {
	setObjTexture(WALL);
}

Collision_Effect  Wall::handleCollision(GameObject& other) {
	return other.handleCollision(*this);
}
Collision_Effect Wall::handleCollision(BoomberMan& other) {
	return Collision_Effect::NO_EFFECT;
}
