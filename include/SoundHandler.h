#pragma once

#include <SFML/Audio.hpp>
#include <SFML/Network.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

const int SOUND_NUM = 13;

enum Sound_ENUM {
    DEATH,
    FREEZE,
    GAME_OVER_SND,
    GAME_START,
    FREEZE_END,
    SELECTED,
    WON_LEVEL,
    FINAL_WIN_SND,
    PRESSED,
    EXPLOSION_SOUND,
    OPEN_DOOR,
    ATE_LIVE_GIFT,
    ATE_TIME_GIFT,

};

class SoundHandler {
public:
    ~SoundHandler();
    static SoundHandler& getInstance();

    void playSound(Sound_ENUM id) ;

private:
    SoundHandler();

    std::string m_soundNames[SOUND_NUM] = {
        "death.wav", "freeze_end.wav",
        "game_over.wav",  "game_start.wav", "freeze_end.wav",
          "selected.wav",   
         "won_level.wav",  "final_win.wav" , "pressed.wav" , "Explosion.mp3" ,"open_door.wav" , "life_ate.wav","time_ate.wav" };

    sf::SoundBuffer m_buffers[SOUND_NUM];
    sf::Sound m_sound;
    sf::Sound m_sounds[SOUND_NUM];
    
};
