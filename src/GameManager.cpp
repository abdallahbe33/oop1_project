
#include "GameManager.h"
#include <stdexcept>
#include <iostream> // For debugging

GameManager::GameManager()
    : m_window(sf::RenderWindow(sf::VideoMode(WIDTH, HEIGHT), "BOOMBERMAN", sf::Style::Close | sf::Style::Titlebar)),
    m_gameState(MAIN_MENU), m_currentLevel(1) // Initialize variables
{
    m_backgroundMusic.openFromFile("GAMESOUND.mp3");
    m_backgroundMusic.setLoop(true); // Ensure the music loops
    m_backgroundMusic.setVolume(26); // Set volume (0 to 100)
    m_backgroundMusic.play(); // Play the music
    m_window.setFramerateLimit(60);
}

void GameManager::run() {
   
    while (m_window.isOpen()) {
        update();
        drawWindow();
    }
}
void GameManager::update() {
    sf::Event m_event;
      while (m_window.pollEvent(m_event)) {
        if (m_event.type == sf::Event::Closed) {
            m_window.close();
        }

        else if (m_event.type == sf::Event::KeyPressed) {

            if (m_event.key.code == sf::Keyboard::Escape) { // Corrected comparison operator
                m_gameState = MAIN_MENU;
            }
            if (m_gameState == MAIN_MENU) {
                int newState = m_mainMenu.buttonPressedKeyboard(&m_window, m_event);
                if (newState != MAIN_MENU) {
                    m_gameState = newState;

                    if (m_gameState == EXIT) {
                        m_backgroundMusic.stop();
                        m_window.close();
                    }
                }
            }

        }
    }
     
    if (m_gameState == PLAY) {
       

        if (m_board.DoorIsOpen()) {
            ++m_currentLevel;
            m_board.setScore(m_board.getScore() + ESCAPE_GUARD_PTS * m_board.getGuardNum());
            m_board.setScore(m_board.getScore() + WIN_LIVEL);
            sf::Sprite texture;
            SoundHandler::getInstance().playSound(Sound_ENUM::WON_LEVEL);
            texture.setTexture(*(TextureHandler::getInstance().getGameScreen(LEVELUP)));
            m_window.draw(texture);
            m_window.display();
            sf::sleep(sf::seconds(1.5));
            if (!m_board.loadNextLevel(m_currentLevel)) {
                
                sf::Sprite texture;
                texture.setTexture(*(TextureHandler::getInstance().getGameScreen(WIN_GAME)));
                m_window.draw(texture);
                m_window.display();
                SoundHandler::getInstance().playSound(Sound_ENUM::FINAL_WIN_SND);
                sf::sleep(sf::seconds(1.5));
                m_window.clear();
               m_gameState = MAIN_MENU;
               m_currentLevel = 1;
               m_board.loadNextLevel(m_currentLevel);
   
                return;
            }

            if (m_currentLevel > 1) {
                m_board.resetTimers();
            }
        }

        if (m_board.remainningTime() <= 0) {
            m_board.resetLevelScore();
            m_board.loadNextLevel(m_currentLevel);
            m_board.resetTimers();
        }
        if (m_board.getBoomberManLive() <= 0) {
            std::cout << "Game Over!\n";
            m_board.setScore(0);
            SoundHandler::getInstance().playSound(Sound_ENUM::GAME_OVER_SND);
            sf::Sprite texture;
            texture.setTexture(*(TextureHandler::getInstance().getGameScreen(LOSEGAME)));
            m_window.draw(texture);
            m_window.display();
            sf::sleep(sf::seconds(1));
            m_window.clear();
            m_gameState = MAIN_MENU;
            m_currentLevel = 1;
            m_board.loadNextLevel(m_currentLevel) ;
        }
        m_board.updateObjects(m_event , &m_window);
    }
}

void GameManager::drawWindow() {
    m_window.clear();

    switch (m_gameState) {

    case MAIN_MENU:
        m_mainMenu.drawMainMenu(&m_window);
        break;
    case PLAY:
        m_mainMenu.drawBackGround(&m_window);
        m_board.renderObjects(&m_window);
        break;
    case INSTRUCTION:
        m_mainMenu.drawHelpPage(&m_window);
        break;
    default:
        break;
    }
    m_window.display();
}