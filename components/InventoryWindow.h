//
// Created by Kristina Magnussen on 14.01.2023
//

#pragma once

#include "../components/components.h"
#include "../ecs/ECS.h"
#include "../systems/MenuSystem.h"

class InventoryWindow : public MenuElement {
  public:
    InventoryWindow(ecs::EntityId menuEntity, const sf::Vector2f &position, const sf::Vector2f &size,
               const std::shared_ptr<sf::Texture> texture);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;

  private:
    const ecs::EntityId menu;
    sf::RectangleShape inventoryWindow;
};

class InventoryMenuButton : public MenuElement {
  public:
    InventoryMenuButton (ecs::EntityId menuEntity, const sf::Vector2f &position, const sf::Vector2f &size,
               const std::shared_ptr<sf::Texture> texture);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;

  private:
    const ecs::EntityId menu;
    sf::RectangleShape inventoryMenuButton;
};




