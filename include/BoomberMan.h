#pragma once

#include "MovingObject.h"
#include "StaticObject.h"
class BoomberMan : public MovingObject {
public:
	BoomberMan(float x, float y, float size_x, float size_y, float speed, int lives);

	void move(sf::Time deltaTime)override;

	int getLives() const;
	//============-COLISIONS-====================

	virtual Collision_Effect handleCollision(GameObject&);

	virtual Collision_Effect handleCollision(Guard&) override;
	virtual Collision_Effect handleCollision(Door&) override;

	virtual Collision_Effect handleCollision(Rock&) override;

	virtual Collision_Effect handleCollision(Wall&) override;

	virtual Collision_Effect handleCollision(Boom&) override;

private:
	sf::Texture m_BoomberManTexure;
	int m_lives;
};