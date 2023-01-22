//
// Created by chris on 21.01.2023.
//

#include "EntityCollisionSystem.h"

#include <utility>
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
                auto doorOpen = ecs.getComponent<DoorOpen>(entity);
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

    auto player = game.getPlayer();
    auto playerShapeEntity = game.getPlayerShapeEntity();   // new data with initial pos of palyer
    auto &position = ecs.getComponent<Position>(player);
    auto &cameraPosition = ecs.getComponent<CameraPosition>(player);
    position->setPosition(playerShapeEntity.position);
    cameraPosition->setPosition(playerShapeEntity.position);
}
