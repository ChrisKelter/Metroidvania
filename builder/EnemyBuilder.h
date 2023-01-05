//
// Created by Oskar Neuhuber on 29.11.22.
//

#pragma once

#include "../TextureManager.h"
#include "Builder.h"
class EnemyBuilder : public Builder {
  public:
    ecs::EntityId build(ecs::EntityId target, sf::Vector2f position);
    ecs::EntityId buildRanged(ecs::EntityId target, sf::Vector2f position);
    EnemyBuilder(ecs::ECS &ecs, TextureManager &textureManager);

  private:
    TextureManager &textureManager;
};
