//
// Created by Oskar Neuhuber on 08.01.23.
//

#include "ProjectileSystem.h"

void ProjectileSystem::update(const ecs::ECS &ecs)
{

    std::vector<ecs::EntityId> projectiles;
    std::copy_if(entities.begin(), entities.end(), std::back_inserter(projectiles),
                 [this](ecs::EntityId e) { return getComponent<Collider>(e).type == ColliderType::projectile; });

    for (const auto projectileId : projectiles) {
        const sf::FloatRect &projectileBounds = getComponent<Collider>(projectileId)->getGlobalBounds();
        const auto projectile = ecs.getComponent<FiredProjectile>(projectileId);

        for (const auto entity : entities) {
            if (projectileId == entity || projectile.shooter == entity) {
                continue;
            }

            auto &collider = getComponent<Collider>(entity);
            if (collider.type == ColliderType::none || collider.type == ColliderType::ladder) {
                continue;
            }

            if (!projectileBounds.intersects(collider->getGlobalBounds())) {
                continue;
            }

            if (collider.type == ColliderType::player) {
                ecs.getComponent<Health>(entity).current -= projectile.damage;
            }

            ecs.getComponent<Health>(projectileId).current = 0;
            break;
        }
    }
}
