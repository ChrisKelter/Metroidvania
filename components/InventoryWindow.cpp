//
// Created by Kristina Magnussen on 09.12.22.
//

#include "InventoryWindow.h"

InventoryWindow::InventoryWindow(const ecs::EntityId menu, const sf::Vector2f &position, const sf::Vector2f &size,
                       const std::shared_ptr<sf::Texture> bgTexture)
    : menu(menu)
{
    inventoryWindow = sf::RectangleShape(size);
    inventoryWindow.setFillColor(sf::Color::Transparent);
    inventoryWindow.setSize(size);
    inventoryWindow.setPosition(position);
    inventoryWindow.setTexture(bgTexture.get());
}

void InventoryWindow::update(const ecs::ECS &ecs)
{
    auto &state = ecs.getComponent<CurrentState>(menu);
    if (state == CurrentState::paused) {
        inventoryWindow.setFillColor(sf::Color::White);
    } else {
        inventoryWindow.setFillColor(sf::Color::Transparent);
    }
}

void InventoryWindow::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    target.draw(inventoryWindow, states);
}

InventoryMenuButton::InventoryMenuButton(const ecs::EntityId menu, const sf::Vector2f &position, const sf::Vector2f &size,
                       const std::shared_ptr<sf::Texture> buttonTexture)
    : menu(menu)
{
    inventoryMenuButton = sf::RectangleShape(size);
    inventoryMenuButton.setFillColor(sf::Color::Transparent);
    inventoryMenuButton.setSize(size);
    inventoryMenuButton.setPosition(position);
    inventoryMenuButton.setTexture(buttonTexture.get());
}

void InventoryMenuButton::update(const ecs::ECS &ecs)
{
    const auto &state = ecs.getComponent<CurrentState>(menu);
    if (state == CurrentState::paused) {
        inventoryMenuButton.setFillColor(sf::Color::White);
    } else {
        inventoryMenuButton.setFillColor(sf::Color::Transparent);
    }
}

void InventoryMenuButton::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    target.draw(inventoryMenuButton, states);
}

