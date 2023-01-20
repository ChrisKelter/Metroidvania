//
// Created by Kristina Magnussen on 09.12.22.
//

#include "MenuWindow.h"

MenuWindow::MenuWindow(const ecs::EntityId menu, const sf::Vector2f &position, const sf::Vector2f &size,
                       const std::shared_ptr<sf::Texture> bgTexture)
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
        menuWindow.setFillColor(sf::Color::White);
    } else {
        menuWindow.setFillColor(sf::Color::Transparent);
    }
}

void MenuWindow::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    target.draw(menuWindow, states);
}

MenuButton::MenuButton(const ecs::EntityId menu, const sf::Vector2f &position, const sf::Vector2f &size,
                       const std::shared_ptr<sf::Texture> buttonTexture)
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
    } else {
        menuButton.setFillColor(sf::Color::Transparent);
    }
}

void MenuButton::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    target.draw(menuButton, states);
}

MainMenuWindow::MainMenuWindow(const ecs::EntityId menu, const sf::Vector2f &position, const sf::Vector2f &size,
                               const std::shared_ptr<sf::Texture> bgTexture)
    : menu(menu)
{
    std::cout << "Creating MainMenuWindow" << std::endl;
    mainMenuWindow = sf::RectangleShape(size);
    mainMenuWindow.setFillColor(sf::Color::Transparent);
    mainMenuWindow.setSize(size);
    mainMenuWindow.setPosition(position);
    mainMenuWindow.setTexture(bgTexture.get());
}

void MainMenuWindow::update(const ecs::ECS &ecs)
{
    auto &state = ecs.getComponent<CurrentState>(menu);
    if ((state == CurrentState::mainMenu) || (state == CurrentState::playerDead) || (state == CurrentState::gameWon)) {
        mainMenuWindow.setFillColor(sf::Color::White);
    }

    else {
        mainMenuWindow.setFillColor(sf::Color::Transparent);
    }
}

void MainMenuWindow::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    target.draw(mainMenuWindow, states);
}

MainMenuButton::MainMenuButton(const ecs::EntityId menu, const sf::Vector2f &position, const sf::Vector2f &size,
                               const std::shared_ptr<sf::Texture> buttonTexture)
    : menu(menu)
{
    mainMenuButton = sf::RectangleShape(size);
    mainMenuButton.setFillColor(sf::Color::Transparent);
    mainMenuButton.setSize(size);
    mainMenuButton.setPosition(position);
    mainMenuButton.setTexture(buttonTexture.get());
}

void MainMenuButton::update(const ecs::ECS &ecs)
{
    auto &state = ecs.getComponent<CurrentState>(menu);
    if (state == CurrentState::mainMenu) {
        mainMenuButton.setFillColor(sf::Color::White);
    } else {
        mainMenuButton.setFillColor(sf::Color::Transparent);
    }
}

void MainMenuButton::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    target.draw(mainMenuButton, states);
}

GameOverElement::GameOverElement(const ecs::EntityId menu, const sf::Vector2f &position, const sf::Vector2f &size,
                                 const std::shared_ptr<sf::Texture> winTexture,
                                 const std::shared_ptr<sf::Texture> deathTexture)
    : menu(menu)
{
    winText = sf::RectangleShape(size);
    winText.setFillColor(sf::Color::Transparent);
    winText.setSize(size);
    winText.setPosition(position);
    winText.setTexture(winTexture.get());

    deathText = sf::RectangleShape(size);
    deathText.setFillColor(sf::Color::Transparent);
    deathText.setSize(size);
    deathText.setPosition(position);
    deathText.setTexture(deathTexture.get());
}

void GameOverElement::update(const ecs::ECS &ecs)
{
    auto &state = ecs.getComponent<CurrentState>(menu);
    if (state == CurrentState::gameWon) {
        winText.setFillColor(sf::Color::White);
        std::cout << "Draw win text" << std::endl; 
    } else if (state == CurrentState::playerDead) {
        deathText.setFillColor(sf::Color::White);
    } else {
        winText.setFillColor(sf::Color::Transparent);
        deathText.setFillColor(sf::Color::Transparent);
    }
}

void GameOverElement::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    target.draw(winText, states);
    target.draw(deathText, states);
}


StatsWindow::StatsWindow(const ecs::EntityId menu, const sf::Vector2f &position, const sf::Vector2f &size,
                       const std::shared_ptr<sf::Texture> bgTexture)
    : menu(menu)
{
    statsWindow = sf::RectangleShape(size);
    statsWindow.setFillColor(sf::Color::Transparent);
    statsWindow.setSize(size);
    statsWindow.setPosition(position);
    statsWindow.setTexture(bgTexture.get());
}

void StatsWindow::update(const ecs::ECS &ecs)
{
    auto &state = ecs.getComponent<CurrentState>(menu);
    if (state == CurrentState::statsMenu) {
        statsWindow.setFillColor(sf::Color::White);
    } else {
        statsWindow.setFillColor(sf::Color::Transparent);
    }
}

void StatsWindow::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    target.draw(statsWindow, states);
}

StatsButton::StatsButton(const ecs::EntityId menu, const sf::Vector2f &position, const sf::Vector2f &size,
                       const std::shared_ptr<sf::Texture> buttonTexture)
    : menu(menu)
{
    statsButton = sf::RectangleShape(size);
    statsButton.setFillColor(sf::Color::Transparent);
    statsButton.setSize(size);
    statsButton.setPosition(position);
    statsButton.setTexture(buttonTexture.get());
}

void StatsButton::update(const ecs::ECS &ecs)
{
    auto &state = ecs.getComponent<CurrentState>(menu);
    if (state == CurrentState::statsMenu) {
        statsButton.setFillColor(sf::Color::White);
    } else {
        statsButton.setFillColor(sf::Color::Transparent);
    }
}

void StatsButton::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    target.draw(statsButton, states);
}



StatsText::StatsText(ecs::EntityId menu, ecs::EntityId player, const sf::Vector2f &position, const sf::Vector2f &size,
               const std::shared_ptr<sf::Font> font)
    : menu(menu)
{
    (void) player; 
    statsText = sf::RectangleShape(size);
    statsText.setFillColor(sf::Color::Transparent);
    statsText.setSize(size);
    statsText.setPosition(position);
    (void) font; 
    //statsButton.setTexture(buttonTexture.get());
}

void StatsText::update(const ecs::ECS &ecs)
{
    auto &state = ecs.getComponent<CurrentState>(menu);
    if (state == CurrentState::statsMenu) {
        statsText.setFillColor(sf::Color::White);
    } else {
        statsText.setFillColor(sf::Color::Transparent);
    }
}

void StatsText::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    target.draw(statsText, states);
}