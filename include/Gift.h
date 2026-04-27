#pragma once
#include"StaticObject.h"
class Gift :public StaticObject
{
public:
	Gift(float x, float y, float size_x, float size_y);
	virtual Collision_Effect handleCollision(GameObject& other);
	virtual Collision_Effect handleCollision(Boom& other);
	
};