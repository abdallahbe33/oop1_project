#pragma once

#include "BoomberMan.h"
#include "StaticObject.h"

class Door : public StaticObject {
public:
	Door(float x, float y, float size_x, float size_y);

	//============-COLISIONS-====================

	virtual  Collision_Effect handleCollision(GameObject&) override;

	virtual Collision_Effect handleCollision(BoomberMan&) override;
};