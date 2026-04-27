#include"Rock.h"

	Rock::Rock(float x, float y, float size_x, float size_y) :StaticObject(x, y, size_x, size_y) {
	setObjTexture(ROCK);
}

Collision_Effect  Rock::handleCollision(GameObject& other) {
	return other.handleCollision(*this);
}
Collision_Effect Rock::handleCollision(BoomberMan& other) {
	return Collision_Effect::NO_EFFECT;
}
Collision_Effect Rock::handleCollision(Boom& other) {
	gotDestroyed();
	return Collision_Effect::ROCK_DISTROYED;
}

