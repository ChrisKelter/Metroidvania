//
// Created by Oskar Neuhuber on 19.01.23.
//

#pragma once

#include "../ecs/ECS.h"
class PersistenceSystem : public ecs::System {
  public:
    void save(const ecs::ECS &ecs);
    void load(ecs::ECS &ecs);

  private:
    const std::string filename = "savegame.toml";
};
