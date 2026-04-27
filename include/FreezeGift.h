#pragma once
#include"Gift.h"
#include "Board.h"
class FreezeGift :public Gift
{
public:
    FreezeGift (float x, float y, float size_x, float size_y);

    virtual Collision_Effect handleCollision(BoomberMan& other)override;
};