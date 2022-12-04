//
// Created by Oskar Neuhuber on 04.12.22.
//

#pragma once

#include "../ecs/ECS.h"
#include "../systems/HudSystem.h"
class HealthBar : public HudElement {
  private:
    const ecs::EntityId player;
    sf::RectangleShape background;
    sf::RectangleShape foreground;

  public:
    HealthBar(ecs::EntityId playerEntity, const sf::Vector2f &position, const sf::Vector2f &size);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(HudSystem &hudSystem) override;
};
