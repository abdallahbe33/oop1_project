#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

const int OBJ_NUM = 13 ;

enum Object {
    BOOMBERMAN,
    GUARD_DRUNK,
    GUARD_SMART,
    SMARTGUARD_FROZEN,
    DRUNKGUARD_FEOZEN,
    DOOR,
    WALL,
    ROCK,
    BOOM,
    GIFT,
    CLOCK,
    HEART,
    EXPLOSION
    
};
enum Collision_Effect {
    LOSE=0,
    WIN_LEVEL=1,
    BoomberMan_DIE=2,
    GUARD_DIE=3,
    FREEZE_GUARDS=4,
    ADD_LIFE=5,
    ADD_TIME=6,
    NO_EFFECT=7,
    ROCK_DISTROYED =8,
    GIFT_DISTROYED=9,
    ERASE_GUARD=10

};
const int GAME_SCREENS = 7;
enum Game_Picture { STARTSCREEN, INSTRUCTION_SCREEN, BACKGROUND_SCREEN,
                    WIN_SCREEN ,WIN_GAME, LEVELUP, LOSEGAME
};
class TextureHandler {
public:
 
    ~TextureHandler();
    static TextureHandler& getInstance();
    sf::Texture* getGameScreen(int screenNum);
    sf::Texture* getObjTexture(int objNum);
private:
      TextureHandler();
    std::string m_imgObj[OBJ_NUM]{ "Boomberman.png", "DrunkGuard.png",
        "SmartGuard.png","FreezeSmartGuard.png","FreezeDrunkGuard.png",
       "Door.png","Wall.png", "Rock.png","Boom.jpg","Gift.png","Clock.png","Heart.png","Explosion.png"};

    sf::Texture m_textures[OBJ_NUM];
    sf::Font m_font;
    std::string GamePicName[GAME_SCREENS] = { "STARTSCREEN.jpg" ,"Information.png" ,"BACKGRAUND.png","winGame.jpg" , "winGame.jpg "  ,"levelUp.png " ,"loseGame.jpg "};
    sf::Texture m_GamePic[GAME_SCREENS];
  
 
};