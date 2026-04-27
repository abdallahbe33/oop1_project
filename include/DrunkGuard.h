#pragma once
#include"Guard.h"

class DrunkGuard : public Guard {
public:
	DrunkGuard(float x, float y, float size_x, float size_y, float speed);
	
	void move(sf::Time deltaTime);


private:
	int m_direction = DIRECTION(rand() % 4);
};
