//
// Created by Oskar Neuhuber on 11.12.22.
//

#pragma once

#include "../ecs/ECS.h"
#include <SFML/System/Time.hpp>
class AttackSystem : public ecs::System {
  public:
    void update(ecs::EntityId player, ecs::ECS &ecs, sf::Time dt);
};
