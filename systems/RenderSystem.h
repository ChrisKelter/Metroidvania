//
// Created by Oskar Neuhuber on 26.10.22.
//
#pragma once
#include "../ecs/ECS.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include "../components/components.h"

class RenderSystem : public ecs::System {
  public:
    void update(sf::RenderWindow &window, ecs::EntityId player);
};
