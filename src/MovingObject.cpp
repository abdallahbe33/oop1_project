#include"MovingObject.h"
sf::Vector2f MovingObject::m_BoomberManPosition = sf::Vector2f(450.f, 450.f);

bool MovingObject::m_freeze = false;

MovingObject::MovingObject(float x, float y, float size_x, float size_y,float speed) :
 GameObject(x, y, size_x, size_y), m_initialPos(sf::Vector2f(x, y)),
m_lastPosition(sf::Vector2f(x, y)),m_speed(speed) {}

sf::Vector2f MovingObject::getInitPos() const { return m_initialPos; }
sf::Vector2f MovingObject::getLastPos() const { return m_lastPosition; }
void MovingObject::setLastPos(const sf::Vector2f& lastPost) {
	m_lastPosition = lastPost;
}
void MovingObject::resetToInitPosition()
{
	setObjPosition(m_initialPos);
}

	void MovingObject::setBoomberManPos(const sf::Vector2f& BoomberManPos) {
		m_BoomberManPosition = BoomberManPos;
	}
	sf::Vector2f MovingObject::getBoomberManPos() { return m_BoomberManPosition; }



	bool MovingObject::isFrozen() { return m_freeze; }

	float MovingObject::getObjSpeed() const { return m_speed; }

	sf::Vector2f MovingObject::getObjDirection() const { return m_direction; }

	//sets the direction of the object
	void MovingObject::resetDirection() { m_direction = sf::Vector2f(0, 0); }

	void MovingObject::directionUp() { m_direction = sf::Vector2f(0, -1); }

	void MovingObject::directionDown() { m_direction = sf::Vector2f(0, 1); }

	void MovingObject::directionRight() { m_direction = sf::Vector2f(1, 0); }

	void MovingObject ::directionLeft() { m_direction = sf::Vector2f(-1, 0); }
	void MovingObject::faceRight() {setObjRotation(0.f); }

	void MovingObject::faceDown() { setObjRotation(90.f); }

	void MovingObject::faceLeft() { setObjRotation(180.f); }

	void MovingObject::faceUp() { setObjRotation(270.f); }
	void MovingObject::setMovObjPos() {
		setObjPosition(getLastPos());
	}

	void MovingObject::update_freeze(bool status)
	{
		m_freeze = status;
	}