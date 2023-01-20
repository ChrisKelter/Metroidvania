//
// Created by Kristina Magnussen on 20.01.2023
//

#pragma once

#include "../components/components.h"
#include "../ecs/ECS.h"
#include "../systems/MenuSystem.h"


class MenuComponent : public MenuElement {
  public:
    MenuComponent(ecs::EntityId menuEntity, const CurrentState state, const sf::Vector2f &position, const sf::Vector2f &size,
               const std::shared_ptr<sf::Texture> texture);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;

  private:
    const ecs::EntityId menu;
    sf::RectangleShape shape;
    const CurrentState state; 
};