//
// Created by Oskar Neuhuber on 26.10.22.
//

#pragma once
#include "../ecs/ECS.h"
#include <SFML/System/Time.hpp>
class PositionSystem : public ecs::System {
  public:
    void update(sf::Time dt);
};
