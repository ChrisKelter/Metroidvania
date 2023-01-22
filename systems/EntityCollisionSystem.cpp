//
// Created by chris on 21.01.2023.
//

#include "EntityCollisionSystem.h"

#include <utility>
void EntityCollisionSystem::update(Game &game, ecs::ECS &ecs) {
    const auto player = game.getPlayer();
    const auto entities = game.getEntities();
    const auto playerCollider = ecs.getComponent<Collider>(player);
    const auto playerGlobalBounds = playerCollider->getGlobalBounds();

    for (auto entity : entities) {
        const auto entityCollider = ecs.getComponent<Collider>(entity);
        const auto entityGlobalBounds = entityCollider->getGlobalBounds();

        if (playerGlobalBounds.intersects(entityGlobalBounds)) {
            if (entityCollider.type == ColliderType::door) {
                const auto doorOpen = ecs.getComponent<DoorOpen>(entity);
                if (doorOpen) {
                    auto doorLink = ecs.getComponent<DoorLink>(entity);
                    switchLevel(game, ecs, doorLink);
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

void EntityCollisionSystem::switchLevel(Game& game, ecs::ECS &ecs, std::string doorLink) {
    // delete all textures except player and load new data from tilemap
    game.switchLevel(std::move(doorLink));

    const auto player = game.getPlayer();
    const auto playerShapeEntity = game.getPlayerShapeEntity();   // new data with initial pos of palyer
    auto &position = ecs.getComponent<Position>(player);
    auto &cameraPosition = ecs.getComponent<CameraPosition>(player);
    position->setPosition(playerShapeEntity.position);
    cameraPosition->setPosition(playerShapeEntity.position);
}
