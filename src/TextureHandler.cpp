
#include "TextureHandler.h"

TextureHandler::~TextureHandler() {}

TextureHandler& TextureHandler::getInstance() {
    static TextureHandler instance;
    return instance;
}

/* loads the textures into an array of textures*/
TextureHandler::TextureHandler() {
    for (int i = 0; i < OBJ_NUM; i++) {
        m_textures[i].loadFromFile(m_imgObj[i]);
    }
   for (int i = 0; i < GAME_SCREENS; i++)
    {
        m_GamePic[i].loadFromFile(GamePicName[i]);
    }
}

/* returns the appropriate texture according to the nmber received*/
sf::Texture* TextureHandler::getObjTexture(int objNum) {
    return &m_textures[objNum];
}
sf::Texture* TextureHandler::getGameScreen(int screenNum) {
    return &m_GamePic[screenNum];
}

