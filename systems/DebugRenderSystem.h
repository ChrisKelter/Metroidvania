//
// Created by Oskar Neuhuber on 11.12.22.
//

#pragma once

#include "../ecs/ECS.h"
#include <SFML/Graphics/RenderWindow.hpp>
class DebugRenderSystem : public ecs::System {
  public:
    void update(sf::RenderWindow &window, bool debug);
};
