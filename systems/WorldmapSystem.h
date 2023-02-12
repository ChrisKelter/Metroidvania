
//
// Created by Kristina Magnussen on 11.01.2023
//

#pragma once 

#include "../components/components.h"
#include "../ecs/ECS.h"
#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <utility>


class WorldmapSystem : public ecs::System {
  sf::View view;
  public:
    void update(const ecs::ECS &ecs);
    void render(sf::RenderWindow &window);
};

struct WorldmapElement : public sf::Drawable {
    virtual void update(const ecs::ECS& ecs) = 0;
};


