//
// Created by chris on 21.01.2023.
//

#include "EntityCollisionSystem.h"
void EntityCollisionSystem::update(Game &game, ecs::ECS &ecs) {
    auto player = game.getPlayer();
    auto entities = game.getEntities();
    auto playerCollider = ecs.getComponent<Collider>(player);
    auto playerGlobalBounds = playerCollider->getGlobalBounds();

    for (auto entity : entities) {
        auto entityCollider = ecs.getComponent<Collider>(entity);
        auto entityGlobalBounds = entityCollider->getGlobalBounds();

        if (playerGlobalBounds.intersects(entityGlobalBounds)) {
            switch (entityCollider.type) {
            case ColliderType::door:
                std::cout << "door collsion" << std::endl;
                break ;
            case ColliderType::save:
                std::cout << "savepoint collision" << std::endl;
                break;
            case ColliderType::chest:
                std::cout << "chest collision" << std::endl;
                break;
            case ColliderType::none:
            case ColliderType::ground:
            case ColliderType::ladder:
            case ColliderType::projectile:
            case ColliderType::player:
                break;
            }

        }
    }
}
