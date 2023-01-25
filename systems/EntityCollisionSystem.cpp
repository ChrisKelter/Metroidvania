//
// Created by chris on 21.01.2023.
//

#include "EntityCollisionSystem.h"
#include "../components/ActionState.h"

#include <utility>
void EntityCollisionSystem::update(sf::Time dt, Game &game, ecs::ECS &ecs) {
    const auto player = game.getPlayer();
    const auto entities = game.getEntities();
    const auto playerCollider = ecs.getComponent<Collider>(player);
    const auto playerGlobalBounds = playerCollider->getGlobalBounds();
    auto &actionState = ecs.getComponent<ActionState>(player);

    // execute new key pressed
    if (actionState.currentInteractionTimer > sf::Time::Zero) {
        actionState.currentInteractionTimer -= dt;
        return ;
    }


    // do nothing if we do not want to interact
    if(!actionState.isInAction(Action::interact))
        return ;


    actionState.currentInteractionTimer = actionState.interactionDuration;

    for (auto entity : entities) {
        const auto entityCollider = ecs.getComponent<Collider>(entity);
        const auto entityGlobalBounds = entityCollider->getGlobalBounds();

        if (playerGlobalBounds.intersects(entityGlobalBounds)) {
            if (entityCollider.type == ColliderType::door) {
                const auto door = ecs.getComponent<Door>(entity);
                if (door.open) {
                    switchLevel(game, ecs, door);
                    actionState.removeAction(Action::interact);
                    return ;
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

void EntityCollisionSystem::switchLevel(Game& game, ecs::ECS &ecs, Door door) {
    // delete all textures except player and load new data from tilemap
    game.switchLevel(std::move(door.link));

    const auto player = game.getPlayer();
    const auto playerShapeEntity = game.getPlayerShapeEntity();   // new data with initial pos of palyer
    auto &position = ecs.getComponent<Position>(player);
    auto &cameraPosition = ecs.getComponent<CameraPosition>(player);
    position->setPosition(door.linkPosition);
    cameraPosition->setPosition(door.linkPosition);
    std::cout << "switch level, set position of player to door position" << std::endl;
    //position->setPosition(playerShapeEntity.position);
    //cameraPosition->setPosition(playerShapeEntity.position);
}
