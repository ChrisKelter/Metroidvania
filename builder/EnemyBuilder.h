//
// Created by Oskar Neuhuber on 29.11.22.
//

#pragma once

#include "../components/ActionState.h"
#include "../components/AnimatedSprite.h"
#include "../components/Persistable.h"
#include "../manager/TextureManager.h"
#include "../statemachine/EnemyStates.h"
#include "Builder.h"
#include "ProjectileBuilder.h"

class EnemyBuilder : public Builder {
  public:
    ecs::EntityId buildMelee(ecs::EntityId target, const std::string &instanceId, sf::Vector2f position,
                             sf::Vector2f scale);
    ecs::EntityId buildRanged(ecs::EntityId target, const std::string &instanceId, sf::Vector2f position,
                              const ProjectileBuilder &projectileBuilder, sf::Vector2f scale);
    ecs::EntityId buildBoss(ecs::EntityId target, const std::string &instanceId, sf::Vector2f position,
                              const ProjectileBuilder &projectileBuilder, sf::Vector2f scale);
    EnemyBuilder(ecs::ECS &ecs, TextureManager &textureManager, SoundManager &soundManager);

  private:
    TextureManager &textureManager;
    SoundManager &soundManager;
};
