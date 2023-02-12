//
// Created by Oskar Neuhuber on 08.01.23.
//

#pragma once

#include "../components/components.h"
#include "../ecs/ECS.h"
#include "../manager/TextureManager.h"
#include "../ecs/ECS.h"

class ProjectileBuilder {
  public:
    ProjectileBuilder(ecs::ECS &ecs, TextureManager &textureManager) : ecs(ecs), textureManager(textureManager) {}
    ecs::EntityId buildBullet(sf::Vector2f startPosition, sf::Vector2f targetPosition, RangedAttack attack,
                              ecs::EntityId shooter) const;
    ecs::EntityId buildFireball(sf::Vector2f startPosition, sf::Vector2f targetPosition, RangedAttack attack,
                                ecs::EntityId shooter) const;

  private:
    ecs::ECS &ecs;
    TextureManager &textureManager;
    struct ProjectileOptions {
        sf::Vector2f startPosition;
        sf::Vector2f targetPosition;
        RangedAttack attack;
        ecs::EntityId shooter;
        sf::Vector2f scale;
        std::string texturePath;
        sf::IntRect textureRect;
    };

    ecs::EntityId buildProjectile(const ProjectileOptions& po) const;
};
