//
// Created by Oskar Neuhuber on 04.12.22.
//

#include "MenuWindow.h"

MenuWindow::MenuWindow(const ecs::EntityId menu, const sf::Vector2f &position, const sf::Vector2f &size, const std::shared_ptr<sf::Texture> bgTexture) : menu(menu)
{

    menuWindow = sf::RectangleShape(size);
    menuWindow.setFillColor(sf::Color::Transparent);
    menuWindow.setSize(size);
    menuWindow.setPosition(position);
    menuWindow.setTexture(bgTexture.get()); 

    sf::Font font;
    font.loadFromFile("../resources/fonts/UbuntuMono-Bold.ttf");
    /*
    button1.setFont(font);
    button1.setCharacterSize(20);
    button1.setString("Play");
    button1.setPosition({130, 210});
    button2.setFont(font);
    button2.setCharacterSize(20);
    button2.setString("Exit");
    button2.setPosition({130, 230});
    */
}

void MenuWindow::update(const ecs::ECS &ecs)
{
    auto &state = ecs.getComponent<CurrentState>(menu);
    if (state == CurrentState::paused) {
        menuWindow.setFillColor(sf::Color{55, 55, 55, 255});
        /*
        button1.setFillColor(sf::Color::White);
        button2.setFillColor(sf::Color::White);
        */
    }
}

void MenuWindow::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    target.draw(menuWindow, states);
    /*
    target.draw(button1, states); 
    target.draw(button2, states); 
    */
}
