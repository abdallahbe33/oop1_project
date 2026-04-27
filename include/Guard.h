#pragma once
#include"MovingObject.h" 
#include "BoomberMan.h"

enum DIRECTION { UP, RIGHT, DOWN, LEFT };

class Guard : public MovingObject {
public:
	Guard(float x, float y, float size_x, float size_y, float speed);

	//============-COLISIONS-====================
	void setFreeze();

	virtual Collision_Effect handleCollision(GameObject& other)override;
	virtual Collision_Effect handleCollision(BoomberMan&) override;
	virtual Collision_Effect handleCollision(Wall&) override;
	virtual Collision_Effect handleCollision(Rock&) override;
	virtual Collision_Effect handleCollision(Gift&) override;
	virtual Collision_Effect handleCollision(Boom&) override;
	virtual Collision_Effect handleCollision(Door&) override;
	virtual Collision_Effect handleCollision(Guard&)override;

private:
	bool is_frozen = false;
};