#include "Board.h"
Board::Board() : m_currentLevel(1), m_statusBar(3, 1), m_lives(3), m_score(0) {}

void Board::updateObjects(sf::Event event, sf::RenderWindow* target) {

    sf::Vector2f boomPos;
    Collision_Effect movePoints = Collision_Effect::NO_EFFECT;

    if (m_activeBoom > 0)
    {
        for (const auto& obj : m_staticObjects) {
            if (auto boom = dynamic_cast<Boom*>(obj.get())) {
                boomPos = boom->getObjPosition();
                if (boom->explusionTime(m_clock.getElapsedTime()))
                {
                    std::cout << m_activeBoom << std::endl;
                    --m_activeBoom;
                    m_boomIsActive = true;
                    SoundHandler::getInstance().playSound(Sound_ENUM::EXPLOSION_SOUND);
                    explusionArea(boomPos);
                    renderObjects(target);
                    target->display();
                    sf::sleep(sf::seconds(0.04));
                }
            }
        }
    }
    if (m_isFrozen) {
        m_freezeCurrTime = m_clock.getElapsedTime();
        if (m_freezeCurrTime.asSeconds() - m_freezeTimeStart.asSeconds() >=
            FREEZE_TIME) {
            m_isFrozen = false;
            SoundHandler::getInstance().playSound(Sound_ENUM::FREEZE_END);

            for (size_t i = 0; i < m_MovingObjects.size(); i++) {
                m_MovingObjects[i]->update_freeze(false);
            }
        }
    }
    const auto deltaTime = m_movementClock.restart();
    for (size_t i = 0; i < m_MovingObjects.size(); i++) {
        if (auto boomberMan = dynamic_cast<BoomberMan*>(m_MovingObjects[i].get())) {
            for (size_t j = 0; j < m_MovingObjects.size(); j++) {
                if (i != j) {


                    if (boomberMan->getObjBound().intersects(m_MovingObjects[j]->getObjBound())) {
                        movePoints = boomberMan->handleCollision(*m_MovingObjects[j]);
                        // If the BoomberMan dies from collision with Guard
                        if (movePoints == Collision_Effect::BoomberMan_DIE) {
                            SoundHandler::getInstance().playSound(Sound_ENUM::DEATH);
                            --m_lives;
                            m_statusBar.setLives(m_lives);
                            for (size_t o = 0; o < m_MovingObjects.size(); o++) {
                                m_MovingObjects[o]->resetToInitPosition();
                            }
                        }
                    }
                }

            }
        }

        // move the moving objects


        (*m_MovingObjects[i]).move(deltaTime);

        // check collision with the static objects
        for (size_t k = 0; k < m_staticObjects.size(); k++) {
            if ((*m_MovingObjects[i]).getObjBound().intersects(m_staticObjects[k]->getObjBound())) {
                movePoints = m_MovingObjects[i]->handleCollision(*m_staticObjects[k]);


                switch (movePoints) {
                case Collision_Effect::ADD_TIME:
                    SoundHandler::getInstance().playSound(Sound_ENUM::ATE_TIME_GIFT);
                    m_statusBar.setScore(m_score += GIFT_PTS);

                    if (m_timeLimit != -1) {
                        m_timeLimit += TIME_BONUS;
                    }
                    break;

                case Collision_Effect::WIN_LEVEL:
                    Door_Is_Open = true;
                    SoundHandler::getInstance().playSound(Sound_ENUM::OPEN_DOOR);
                    break;
                case Collision_Effect::FREEZE_GUARDS:
                    SoundHandler::getInstance().playSound(Sound_ENUM::FREEZE);
                    m_statusBar.setScore(m_score += GIFT_PTS);
                    m_isFrozen = true;
                    m_freezeTimeStart = m_clock.getElapsedTime();
                    m_freezeCurrTime = m_freezeTimeStart;
                    for (size_t i = 0; i < m_MovingObjects.size(); i++) {
                        m_MovingObjects[i]->update_freeze(true);
                    }

                    break;
                case Collision_Effect::ADD_LIFE:
                    SoundHandler::getInstance().playSound(Sound_ENUM::ATE_LIVE_GIFT);
                    m_statusBar.setScore(m_score += GIFT_PTS);

                    m_statusBar.setLives(++m_lives);
                    break;
                case Collision_Effect::NO_EFFECT:
                    m_MovingObjects[i]->setMovObjPos();
                    break;
                case Collision_Effect::ERASE_GUARD:
                    m_MovingObjects[i + 1]->gotDestroyed();
                    break;
                case Collision_Effect::GUARD_DIE:
                    if (m_boomIsActive)
                    {

                        m_statusBar.setScore(m_score += KILLED_GUARD_PTS);
                        m_MovingObjects[i]->gotDestroyed();
                    }
                    break;
                case Collision_Effect::BoomberMan_DIE:
                    if (m_boomIsActive)
                    {
                        SoundHandler::getInstance().playSound(Sound_ENUM::DEATH);
                        --m_lives;

                        std::cout << "die55";
                        m_statusBar.setLives(m_lives);
                        for (size_t o = 0; o < m_MovingObjects.size(); o++) {
                            m_MovingObjects[o]->resetToInitPosition();
                        }
                        m_boomIsActive = false;
                        break;
                    }
                    break;
                }


            }
        }
    }
    if (m_boomIsActive) {
        for (const auto& obj : m_staticObjects) {
            if (auto boom = dynamic_cast<Boom*>(obj.get())) {
                for (auto& staticObj : m_staticObjects) {
                    if (boom->getObjBound().intersects(staticObj->getObjBound())) {
                        movePoints = staticObj->handleCollision(*boom);
                        switch (movePoints) {
                        case Collision_Effect::ROCK_DISTROYED:
                            staticObj->gotDestroyed();
                            break;
                        case Collision_Effect::GIFT_DISTROYED:
                            staticObj->gotDestroyed();
                            break;
                        default:
                            break;
                        }
                    }
                }
            }
        }
    }
    eraseExplusionArea();
    auto it = m_staticObjects.begin();
    while (it != m_staticObjects.end()) {
        // If element is even number then delete it
        if ((*it)->isDestroyed()) {
            it = m_staticObjects.erase(it);
        }
        else {
            it++;
        }
    }
    auto movObject = m_MovingObjects.begin();
    while (movObject != m_MovingObjects.end()) {
        if ((*movObject)->isDestroyed()) {
            movObject = m_MovingObjects.erase(movObject);
        }
        else {
            movObject++;
        }
    }

    if (event.key.code == sf::Keyboard::B)
    {
        BoomDroped();
    }
    m_boomIsActive = false;
}

void  Board::BoomDroped()
{
    int tileSize = 400 / std::max(m_rows, m_cols);
    MovingObject* p = m_MovingObjects[0].get();
    m_staticObjects.push_back(std::make_unique<Boom>(
        ((p)->getBoomberManPos()).x, ((p)->getBoomberManPos()).y, tileSize,
        tileSize, m_clock.getElapsedTime(), false));
    ++m_activeBoom;
}


bool Board::DoorIsOpen()const
{
    return Door_Is_Open;
}

int Board::getCurrentLevel() const { return m_currentLevel; }


int Board::getBoomberManLive() const { return m_lives; }

int Board::remainningTime() const {
    return m_timeLimit == -1 ? 1
        : m_timeLimit - m_clock.getElapsedTime().asSeconds();
}

void Board::resetLevelScore() { m_score = m_levelInitScore; }

void Board::renderObjects(sf::RenderWindow* target) {
    m_statusBar.setTimer(m_clock.getElapsedTime().asSeconds());

    if (m_timeLimit != -1) {
        m_statusBar.setbackwardTimer(m_timeLimit -
            m_clock.getElapsedTime().asSeconds());
    }
    m_statusBar.drawStatusBar(target);

    for (size_t i = 0; i < m_staticObjects.size(); i++) {
        (*m_staticObjects[i]).drawObject(target);
    }

    for (size_t i = 0; i < m_MovingObjects.size(); i++) {
        (*m_MovingObjects[i]).drawObject(target);
    }

}
bool Board::loadNextLevel(int levelNum) {
    m_board.open("Board_" + std::to_string(levelNum) + ".txt");

    if (!m_board.is_open()) {
        std::cout << "error Loding file";
        return false;
    }

    m_levelInitScore = m_score;
    m_statusBar.setScore(m_score);
    m_board >> m_rows >> m_cols >> m_timeLimit;

    if (m_timeLimit == -1) {
        m_statusBar.resetBackClock();
    }
    int tileSize = 900 / std::max(m_rows, m_cols);

    /* init all variables for the current level */
    resetVals(levelNum);

    int randNum;
    char c;
    // loop over the files and push objects to the vectors according to the
    // characters in the file
    for (int i = 0; i < m_rows; i++) {
        c = char(m_board.get());
        for (int j = 0; j < m_cols; j++) {
            c = char(m_board.get());
            if (c != ' ') {

                switch (c) {
                case '/':
                    m_MovingObjects.push_back(std::make_unique<BoomberMan>(
                        float(j * tileSize), float(i * tileSize + TOP_OFFSET),
                        float(tileSize * OBJ_PERCENT), float(tileSize * OBJ_PERCENT),
                        BOOMBERMAN_SPEED, m_lives));
                    break;
                case '!':
                    // random number to decide if the demon is smart or not
                    randNum = rand() % 2;
                    if (randNum == 0) {
                        m_MovingObjects.push_back(std::make_unique<SmartGuard>(
                            float(j * tileSize), float(i * tileSize + TOP_OFFSET),
                            float(tileSize * OBJ_PERCENT), float(tileSize * OBJ_PERCENT),
                            GUARD_SPEED));
                        m_guardNum++;
                    }
                    else {
                        m_MovingObjects.push_back(std::make_unique<DrunkGuard>(
                            float(j * tileSize), float(i * tileSize + TOP_OFFSET),
                            float(tileSize * OBJ_PERCENT), float(tileSize * OBJ_PERCENT),
                            GUARD_SPEED));
                        m_guardNum++;
                    }

                    break;

                case '#':  // Wall
                    m_staticObjects.push_back(std::make_unique<Wall>(
                        float(j * tileSize), float(i * tileSize + TOP_OFFSET), tileSize,
                        tileSize));
                    break;
                case 'D':  // Door
                    m_staticObjects.push_back(std::make_unique<Door>(
                        float(j * tileSize), float(i * tileSize + TOP_OFFSET), tileSize,
                        tileSize));
                    break;
                case '&':
                    m_staticObjects.push_back(std::make_unique<Rock>(
                        float(j * tileSize), float(i * tileSize + TOP_OFFSET), tileSize,
                        tileSize));
                    break;

                case 'G':  // GIFT
                {
                    int giftType;
                    giftType = rand() % 4;
                    switch (giftType) {
                    case 0:
                        m_staticObjects.push_back(std::make_unique<LifeGift>(
                            float(j * tileSize), float(i * tileSize + TOP_OFFSET),
                            tileSize, tileSize));
                        break;
                    case 1:
                        m_staticObjects.push_back(std::make_unique<TimeGift>(
                            float(j * tileSize), float(i * tileSize + TOP_OFFSET),
                            tileSize, tileSize));
                        break;
                    case 2:
                        m_staticObjects.push_back(std::make_unique<FreezeGift>(
                            float(j * tileSize), float(i * tileSize + TOP_OFFSET),
                            tileSize, tileSize));
                        break;
                    case 3:
                        m_staticObjects.push_back(std::make_unique<EraseGuardGift>(
                            float(j * tileSize), float(i * tileSize + TOP_OFFSET),
                            tileSize, tileSize));
                        break;
                    }
                    break;
                default:
                    break;
                }
                }
            }
        }
    }
    resetTimers();

    m_board.close();
    return true;
}
void Board::resetTimers() {
    m_clock.restart();
    m_movementClock.restart();
    m_freezeTimeStart = m_clock.getElapsedTime();
    m_freezeCurrTime = m_freezeTimeStart;
}

void Board::resetVals(int levelNum) {
    m_isFrozen = false;
    m_MovingObjects.clear();
    m_staticObjects.clear();
    m_currentLevel = levelNum;
    Door_Is_Open = false;
    m_lives = 3;
    m_statusBar.setLives(m_lives);
    m_statusBar.seteLevel(m_currentLevel);
}

int Board::getLive()const
{
    return m_lives;
}
void Board::loseOneLife()
{
    --m_lives;
}
void Board::setScore(int newScore)
{
    m_score = newScore;
}
int Board::getScore()const {
    return m_score;
}
int Board::getGuardNum()const {
    return m_guardNum;
}
void Board::explusionArea(sf::Vector2f pos)
{
    int tileSize = 400 / std::max(m_rows, m_cols);
    // Central explosion
    m_staticObjects.push_back(std::make_unique<Boom>(pos.x, pos.y, tileSize, tileSize, true));
    // Adjacent tiles (up, down, left, right)
    m_staticObjects.push_back(std::make_unique<Boom>(pos.x + tileSize, pos.y, tileSize, tileSize, true)); // Right
    m_staticObjects.push_back(std::make_unique<Boom>(pos.x - tileSize, pos.y, tileSize, tileSize, true)); // Left
    m_staticObjects.push_back(std::make_unique<Boom>(pos.x, pos.y + tileSize, tileSize, tileSize, true)); // Down
    m_staticObjects.push_back(std::make_unique<Boom>(pos.x, pos.y - tileSize, tileSize, tileSize, true)); // Up
    m_activeBoom = +5;
}
void Board::eraseExplusionArea()
{
    for (const auto& obj : m_staticObjects) {
        if (auto boom = dynamic_cast<Boom*>(obj.get())) {
            if (boom->expluded())
            {
                boom->gotDestroyed();
            }
        }
    }
}