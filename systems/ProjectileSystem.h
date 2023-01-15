//
// Created by Oskar Neuhuber on 08.01.23.
//

#pragma once

#include "../Game.h"
#include "../ecs/ECS.h"
class ProjectileSystem : public ecs::System {
  public:
    void update(const ecs::ECS &ecs);
};
