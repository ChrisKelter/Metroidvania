//
// Created by Oskar Neuhuber on 29.11.22.
//

#pragma once

#include "../TextureManager.h"
#include "Builder.h"
#include "ProjectileBuilder.h"
class EnemyBuilder : public Builder {
  public:
    ecs::EntityId buildMelee(ecs::EntityId target, sf::Vector2f position, sf::Vector2f scale);
    ecs::EntityId buildRanged(ecs::EntityId target, sf::Vector2f position, const ProjectileBuilder &projectileBuilder, sf::Vector2f scale);
    EnemyBuilder(ecs::ECS &ecs, TextureManager &textureManager);

  private:
    TextureManager &textureManager;
};

