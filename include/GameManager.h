#pragma once

#include <iostream>
#include "Board.h"
#include "MainMenu.h"
const float WIDTH = 1200.f;
const float HEIGHT = 911.f;
class GameManager {
public:
	GameManager();

	void run();
	
	void update();

	void drawWindow();

private:
	sf::RenderWindow m_window;
	int m_currentLevel = 0;
	Board m_board;
	MainMenu m_mainMenu;
	int m_gameState = 0;
	sf::Music m_backgroundMusic;
};