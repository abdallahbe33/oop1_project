#pragma once
#include "GameObject.h"

class MovingObject : public GameObject{
public:

	//====================
	MovingObject(float x, float y, float size_x, float size_y, float speed);
	sf::Vector2f getInitPos() const;
	sf::Vector2f getLastPos() const;
	void setLastPos(const sf::Vector2f& lastPost);

	void resetToInitPosition();

	void setBoomberManPos(const sf::Vector2f& bombermanPos);
	static sf::Vector2f getBoomberManPos() ;
	

	static bool isFrozen();

	float getObjSpeed() const;

	sf::Vector2f getObjDirection() const;
	virtual void move(sf::Time deltaTime) = 0;
	void resetDirection();

	void directionUp();

	void directionDown();

	void directionRight();
	void directionLeft();
	void faceRight();
	void faceDown();
	void faceLeft();
	void faceUp();
	void setMovObjPos();
	void update_freeze(bool status);
private:
	// initial position
	sf::Vector2f m_initialPos;
	sf::Vector2f m_direction = sf::Vector2f(0, 0);
	sf::Vector2f m_lastPosition;
	static sf::Vector2f m_BoomberManPosition;
	static bool m_freeze;
	float m_speed;
};