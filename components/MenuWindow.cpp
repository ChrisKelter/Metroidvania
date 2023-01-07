//
// Created by Kristina Magnussen on 09.12.22.
//

#include "MenuWindow.h"

MenuWindow::MenuWindow(const ecs::EntityId menu, const sf::Vector2f &position,
                       const sf::Vector2f &size, const std::shared_ptr<sf::Texture> bgTexture)
    : menu(menu)
{
    menuWindow = sf::RectangleShape(size);
    menuWindow.setFillColor(sf::Color::Transparent);
    menuWindow.setSize(size);
    menuWindow.setPosition(position);
    menuWindow.setTexture(bgTexture.get());
}

void MenuWindow::update(const ecs::ECS &ecs)
{
    auto &state = ecs.getComponent<CurrentState>(menu);
    if (state == CurrentState::paused) {
        // menuWindow.setFillColor(sf::Color{55, 55, 55, 255});
        menuWindow.setFillColor(sf::Color::White);
    }
}

void MenuWindow::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    target.draw(menuWindow, states);
}

MenuButton::MenuButton(const ecs::EntityId menu, const sf::Vector2f &position,
                       const sf::Vector2f &size, const std::shared_ptr<sf::Texture> buttonTexture)
    : menu(menu)
{
    menuButton = sf::RectangleShape(size);
    menuButton.setFillColor(sf::Color::Transparent);
    menuButton.setSize(size);
    menuButton.setPosition(position);
    menuButton.setTexture(buttonTexture.get());
}

void MenuButton::update(const ecs::ECS &ecs)
{
    auto &state = ecs.getComponent<CurrentState>(menu);
    if (state == CurrentState::paused) {
        menuButton.setFillColor(sf::Color::White);
    }
}

void MenuButton::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    target.draw(menuButton, states);
}