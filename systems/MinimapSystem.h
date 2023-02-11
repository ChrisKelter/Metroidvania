
//
// Created by Kristina Magnussen on 08.01.2023
//

#pragma once 

#include "../components/components.h"
#include "../ecs/ECS.h"
#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <utility>

/**
 * Renders the minimap by drawing all entities with a MinimapComponent
 * onto a separate view on top of the normal view.
 */

class MinimapSystem : public ecs::System {
  sf::View view;
  public:
    void update(const ecs::ECS &ecs);
    void render(sf::RenderWindow &window);
  private:
    std::vector<sf::Sprite> minimapSprites;
};

struct MinimapElement : public sf::Drawable {
    virtual void update(const ecs::ECS& ecs) = 0;
};


