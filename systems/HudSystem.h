//
// Created by Oskar Neuhuber on 04.12.22.
//

#pragma once

#include "../components/components.h"
#include "../ecs/ECS.h"
#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

/**
 * Renders the hud by drawing all entities with a HudComponent
 * onto a separate view on top of the normal view.
 */
class HudSystem : public ecs::System {
  sf::View view;
  public:
    void update(const ecs::ECS &ecs);
    void render(sf::RenderWindow &window);
};

struct HudElement : public sf::Drawable {
    virtual void update(const ecs::ECS& ecs) = 0;
};
