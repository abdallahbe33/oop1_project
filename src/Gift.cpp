 
#include"Gift.h"

Gift::Gift(float x, float y, float size_x, float size_y):StaticObject(x,y,size_x,size_y) {
    setObjTexture(GIFT);
}

 Collision_Effect Gift:: handleCollision(GameObject& other)
{
     return other.handleCollision(*this);
}
 Collision_Effect Gift::handleCollision(Boom& other)
 {
     gotDestroyed();
     return Collision_Effect::GIFT_DISTROYED;
    
 }
