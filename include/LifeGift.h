#pragma once
#include"Gift.h"
#include "Board.h"
class LifeGift :public Gift
{
public:
    LifeGift(float x, float y, float size_x, float size_y);
      

    virtual Collision_Effect handleCollision(BoomberMan& other)override;

};