//
// Created by Kristina Magnussen on 08.01.2023
//

#pragma once

#include "../ecs/ECS.h"
#include "../components/components.h"
#include "../systems/MinimapSystem.h"
#include "../builder/TileBuilder.h"


class Minimap : public MinimapElement {
  public:
    Minimap(ecs::EntityId mapEntity, const sf::Vector2f &position, const sf::Vector2f &size);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;

  private:
    const ecs::EntityId map;
    sf::RectangleShape mapWindow;
}; 



