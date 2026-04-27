#pragma once

#include "Guard.h"

class SmartGuard : public Guard {
public:
	SmartGuard(float x, float y, float size_x, float size_y, float speed);
	void move(sf::Time deltaTime);
};
