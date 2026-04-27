#pragma once
#include"Gift.h"

class TimeGift :public Gift
{
public:
    TimeGift(float x, float y, float size_x, float size_y);
      
    virtual Collision_Effect handleCollision(BoomberMan& other)override;
};