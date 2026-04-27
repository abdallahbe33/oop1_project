#pragma once
#include"Gift.h"
#include "Board.h"
class EraseGuardGift :public Gift
{
public:
    EraseGuardGift(float x, float y, float size_x, float size_y);

    virtual Collision_Effect handleCollision(BoomberMan& other)override;
};