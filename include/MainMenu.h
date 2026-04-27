#pragma once
#pragma once
#include <string>
#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include "SoundHandler.h"
#include"TextureHandler.h"
const int NUM_OPTIONS = 3;
enum GAME_STATE { MAIN_MENU = -1, PLAY, INSTRUCTION, EXIT };


class MainMenu {
public:
    MainMenu();

    void drawMainMenu(sf::RenderWindow* window)const;

    void drawHelpPage(sf::RenderWindow* window)const;
    int buttonPressedKeyboard(sf::RenderWindow* window,
        const sf::Event& event);
    void drawBackGround(sf::RenderWindow* window)const;
    void moveup();
    void movedown();

private:
    sf::Text mainmenu[NUM_OPTIONS];
    sf::Font m_font;
    int selected;
   
};
