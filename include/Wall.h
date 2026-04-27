#pragma once
#include"StaticObject.h"
class Wall :public StaticObject {
public:
	Wall(float x, float y, float size_x, float size_y);

	virtual Collision_Effect handleCollision(GameObject& other) ;

	virtual Collision_Effect handleCollision(BoomberMan& other);

};