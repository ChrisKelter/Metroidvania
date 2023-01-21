//
// Created by Oskar Neuhuber on 30.10.22.
//

#pragma once

#include "../ecs/ECS.h"
#include <SFML/System/Time.hpp>
#include "../components/components.h"
#include "../components/AnimatedSprite.h"

class SpriteSystem : public ecs::System {
  public:
    void update(sf::Time dt, const ecs::ECS &ecs, std::vector<ecs::EntityId> tiles);
};
