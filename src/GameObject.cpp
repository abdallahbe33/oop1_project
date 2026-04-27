#include"GameObject.h"

GameObject::GameObject(float x, float y, float size_x, float size_y){
	
	m_currentPos = sf::Vector2f(x, y);
	m_shape.setPosition(x, y);
	m_shape.setSize(sf::Vector2f(size_x, size_y));
	
}	
void GameObject :: drawObject(sf::RenderWindow* window) {
	window->draw(m_shape);
}
void GameObject::setObjOrigin() {
	m_shape.setOrigin(m_shape.getSize().x / 2, m_shape.getSize().y / 2);
}
void GameObject::setTexture(int objNum) {
	m_shape.setTexture(TextureHandler::getInstance().getObjTexture(objNum));
}
void GameObject::setObjPosition(sf::Vector2f Newpos) {
	m_currentPos = Newpos;
	m_shape.setPosition(m_currentPos);
}
void GameObject::setObjTexture(int objNum) {
	m_shape.setTexture(TextureHandler::getInstance().getObjTexture(objNum));
}

sf::Vector2f GameObject::getObjPosition()const {

	return m_currentPos;
}
sf::Vector2f GameObject:: getObjSize() const {
	return m_shape.getSize();
}
sf::FloatRect GameObject::getObjBound() const {
	return m_shape.getGlobalBounds();
}
void GameObject::setObjRotation(float newRotation) {
	m_shape.setRotation(newRotation);
}

bool GameObject::isDestroyed()const { return m_isDestroyed; }
void GameObject::gotDestroyed() { m_isDestroyed = true; }
