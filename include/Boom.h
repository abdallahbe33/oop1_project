#include"StaticObject.h"

constexpr float Timer = 2.0f;


class Boom : public StaticObject
{
public:
	Boom(float x, float y, float size_x, float size_y,sf::Time timer,bool status);
	Boom(float x, float y, float size_x, float size_y, bool status);
	bool explusionTime(sf::Time currentTime);
	bool expluded()const;

	 Collision_Effect handleCollision(GameObject& other)override;
	 Collision_Effect handleCollision(BoomberMan& other)override;
	 Collision_Effect handleCollision(Guard& other)override;
	 Collision_Effect handleCollision(Gift& other)override;
     Collision_Effect handleCollision(Rock& other)override; 
	
private:

	sf::Time m_explusionTime;
	bool m_expluded = false;
};