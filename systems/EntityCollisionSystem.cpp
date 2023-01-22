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
            if (entityCollider.type == ColliderType::door) {
                auto doorLink = ecs.getComponent<DoorLink>(entity);
                auto doorOpen = ecs.getComponent<DoorOpen>(entity);
                std::cout << "door collsion" << std::endl;
                if (doorOpen) {
                    game.switchLevel(doorLink);
                }
                break ;
            }

            else if (entityCollider.type == ColliderType::save) {
                std::cout << "savepoint collision" << std::endl;
            }

            else if (entityCollider.type == ColliderType::chest) {
                std::cout << "chest collision" << std::endl;
            }
        }
    }
}
