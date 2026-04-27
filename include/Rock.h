#pragma once
#include"StaticObject.h"
class Rock :public StaticObject {
public:
	Rock(float x, float y, float size_x, float size_y);

	virtual Collision_Effect handleCollision(GameObject& other);

	virtual Collision_Effect handleCollision(BoomberMan& other);
	virtual Collision_Effect handleCollision(Boom& other);

};