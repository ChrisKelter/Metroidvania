//
// Created by Oskar Neuhuber on 04.12.22.
//

#include "MenuWindow.h"


MenuWindow::MenuWindow(const ecs::EntityId menu, const sf::Vector2f &position, const sf::Vector2f &size) : menu(menu) {
    const auto borderWidth = size.y / 4;
    const auto innerSize = size - sf::Vector2f(borderWidth, borderWidth);
    const auto innerPosition = position + sf::Vector2f(borderWidth, borderWidth);

    background = sf::RectangleShape(innerSize);
    background.setPosition(innerPosition);
    background.setFillColor(sf::Color::Red);
    background.setOutlineColor(sf::Color::Black);
    background.setOutlineThickness(borderWidth);

    foreground = sf::RectangleShape(innerSize);
    foreground.setPosition(innerPosition);
    foreground.setFillColor(sf::Color::Blue);
}

void MenuWindow::update(const ecs::ECS &ecs) {
    auto& state = ecs.getComponent<CurrentState>(menu); 
    std::cout << state << std::endl; 
    foreground.setSize(sf::Vector2f(background.getSize().x, background.getSize().y));
}

void MenuWindow::draw(sf::RenderTarget &target, sf::RenderStates states) const { 
    target.draw(background, states);
    target.draw(foreground, states);
}

