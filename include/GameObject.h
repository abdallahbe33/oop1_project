#pragma once 
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include"TextureHandler.h"
class Gift;
class Door;
class Rock;
class Wall;
class Boom;
class BoomberMan;
class Guard;
class SmartGuard;
class DrunkGuard;
class StaticObject;
class MovingObject;
class LifeGift;
class TimeGift;
class EraseGuardGift;
class FreezeGift;

class GameObject {
public:
	GameObject(float x, float y, float size_x, float size_y);
	void drawObject(sf::RenderWindow* window);
	void setObjOrigin();
	void setTexture(int objNum);
	sf::Vector2f getObjPosition()const;
	sf::Vector2f getObjSize() const;

	sf::FloatRect getObjBound() const;
	void setObjPosition(sf::Vector2f Newpos);
	void setObjTexture(int objNum);
	virtual ~GameObject() = default;
	void setObjRotation(float newRotation);
	virtual Collision_Effect handleCollision(GameObject&) { return Collision_Effect::NO_EFFECT; };
	virtual Collision_Effect handleCollision(MovingObject&) { return Collision_Effect::NO_EFFECT; };
	virtual Collision_Effect handleCollision(BoomberMan&) { return Collision_Effect::NO_EFFECT; };
	virtual Collision_Effect handleCollision(Guard&) { return Collision_Effect::NO_EFFECT; };
	virtual Collision_Effect handleCollision(Door&) { return Collision_Effect::NO_EFFECT; };
	virtual Collision_Effect handleCollision(Rock&) { return Collision_Effect::NO_EFFECT; };
	virtual Collision_Effect handleCollision(Wall&) { return Collision_Effect::NO_EFFECT; };
	virtual Collision_Effect handleCollision(Gift&) { return Collision_Effect::NO_EFFECT; };
	virtual Collision_Effect  handleCollision(Boom&) { return Collision_Effect::NO_EFFECT; };

	bool isDestroyed()const;
	void gotDestroyed();

private:
	sf::Vector2f m_currentPos;
	sf::Texture m_texture;
	sf::RectangleShape m_shape;
	bool m_isDestroyed = false;
};