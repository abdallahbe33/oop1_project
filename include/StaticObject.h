
#pragma once
#include "GameObject.h"

class StaticObject : public GameObject {
public:
	using GameObject::GameObject;
	StaticObject(float x, float y, float size_x, float size_y);
};
