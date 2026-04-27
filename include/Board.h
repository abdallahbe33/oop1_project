#pragma once

#include <algorithm>
#include <fstream>
#include <iosfwd>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Guard.h"
#include "Door.h"
#include "DrunkGuard.h"
#include "Rock.h"
#include "BoomberMan.h"
#include "SmartGuard.h"
#include "SoundHandler.h"
#include"TextureHandler.h"
#include "StatusBar.h"
#include "Wall.h"
#include "Gift.h"
#include "TimeGift.h"
#include "LifeGift.h"
#include "FreezeGift.h"
#include "EraseGuardGift.h"
#include "Boom.h"

const int GIFT_PTS = 5;
const int KILLED_GUARD_PTS = 5;
const int ESCAPE_GUARD_PTS = 3;
const int WIN_LIVEL = 25;
const int TIME_BONUS = 10;
const int FREEZE_TIME = 5;
const int TOP_OFFSET = 50;
const double OBJ_PERCENT = 0.7;
const float BOOMBERMAN_SPEED = 150.f;
const float GUARD_SPEED = 100.f;
class Board {
public :
	Board();
	void renderObjects(sf::RenderWindow* target);

	void updateObjects(sf::Event event, sf::RenderWindow* target);

	int getCurrentLevel() const;

	int getBoomberManLive() const;
	int remainningTime() const;

	void resetLevelScore();

	bool loadNextLevel(int levelNum);

	void resetTimers();

	bool DoorIsOpen()const;

	int getLive()const;

	void loseOneLife();
	void setScore(int newScore);
	int getScore()const;
	void  BoomDroped();
	int getGuardNum()const;
	void explusionArea(sf::Vector2f pos);

	void eraseExplusionArea();

private:
	std::ifstream m_board;
	std::vector<std::unique_ptr<MovingObject>> m_MovingObjects;
	std::vector<std::unique_ptr<StaticObject>> m_staticObjects;
	int m_rows = 0, m_cols = 0, m_timeLimit = 0;
	int m_currentLevel = 1;
	int m_lives = 3, m_score = 0, m_levelInitScore = 0;
	bool m_isFrozen = false;
	bool Door_Is_Open = false;
	sf::Clock m_clock, m_movementClock;
	sf::Time m_freezeTimeStart, m_freezeCurrTime;
	StatusBar m_statusBar;
	int m_activeBoom = 0;
	bool m_boomIsActive = false;
	void resetVals(int levelNum);
	int m_guardNum = 0;
};