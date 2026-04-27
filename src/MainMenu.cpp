#include "MainMenu.h"

MainMenu::MainMenu() : selected(0) {

    m_font.loadFromFile("BOMBERMA.TTF");
    const std::string options[3] = { "Play", "Instructions", "Exit" };
    const sf::Color defaultColor = sf::Color::White;
    const sf::Color selectedColor = sf::Color{ 255, 204, 0 };

    for (int i = 0; i < NUM_OPTIONS; ++i) {
        mainmenu[i].setFont(m_font);
        mainmenu[i].setString(options[i]);
        mainmenu[i].setCharacterSize(90);
        mainmenu[i].setFillColor(i == 0 ? selectedColor : defaultColor);
        mainmenu[i].setPosition(sf::Vector2f(300, 150 + i * 200));
    }
}
void MainMenu::drawMainMenu(sf::RenderWindow* window) const {
    window->clear();
    sf::Sprite sprite;
    sprite.setTexture(*(TextureHandler::getInstance().getGameScreen(STARTSCREEN)));
    window->draw(sprite);
    for (const auto& option : mainmenu) {
        window->draw(option);
    }
}
void MainMenu::drawHelpPage(sf::RenderWindow* window)const {
    sf::Sprite sprite;
    sprite.setTexture(*(TextureHandler::getInstance().getGameScreen(INSTRUCTION_SCREEN)));
    window->draw(sprite);
}
int MainMenu::buttonPressedKeyboard(sf::RenderWindow* window,
    const sf::Event& event) {
    switch (event.key.code)
    {
    case sf::Keyboard::Up:
        moveup();
        break;
    case sf::Keyboard::Down:
        movedown();
        break;
    case sf::Keyboard::Enter:
        SoundHandler::getInstance().playSound(Sound_ENUM::PRESSED);
        return selected;
        break;
    default:
        break;
    }
    return MAIN_MENU;
}
void MainMenu::moveup()
{
    SoundHandler::getInstance().playSound(Sound_ENUM::SELECTED);
    mainmenu[selected].setFillColor(sf::Color::White);
    selected = (selected - 1 + NUM_OPTIONS) % NUM_OPTIONS; // Wrap around
    mainmenu[selected].setFillColor(sf::Color{ 255, 204, 0 });
}
void MainMenu::movedown()
{
    SoundHandler::getInstance().playSound(Sound_ENUM::SELECTED);
    mainmenu[selected].setFillColor(sf::Color::White);
    selected = (selected + 1) % NUM_OPTIONS; // Wrap around
    mainmenu[selected].setFillColor(sf::Color{ 255, 204, 0 });
}
void MainMenu::drawBackGround(sf::RenderWindow* window)const {

    window->clear();
    sf::Sprite sprite;
    sprite.setTexture(*(TextureHandler::getInstance().getGameScreen(BACKGROUND_SCREEN)));
    window->draw(sprite);

}