//
// Created by chris on 21.01.2023.
//

#include "../components/ActionState.h"
#include "EntityInteractionSystem.h"

#include <utility>
#include "../components/Item.h"
void EntityInteractionSystem::update(sf::Time dt, Game &game, ecs::ECS &ecs) {
    const auto player = game.getPlayer();
    const auto playerCollider = ecs.getComponent<Collider>(player);
    const auto playerGlobalBounds = playerCollider->getGlobalBounds();
    auto &actionState = ecs.getComponent<ActionState>(player);
    auto &inventory = ecs.getComponent<Inventory>(player);

    // execute new key pressed
    if (actionState.currentInteractionTimer > sf::Time::Zero) {
        actionState.currentInteractionTimer -= dt;
        return ;
    }


    // do nothing if we do not want to interact
    if(!actionState.isInAction(Action::interact))
        return ;


    actionState.currentInteractionTimer = actionState.interactionDuration;
    std::vector<ecs::EntityId> toRemove;

    for (auto entity : entities) {
        const auto entityCollider = ecs.getComponent<Collider>(entity);
        const auto entityGlobalBounds = entityCollider->getGlobalBounds();

        if (playerGlobalBounds.intersects(entityGlobalBounds)) {
            if (entityCollider.type == ColliderType::door) {
                auto& door = ecs.getComponent<Door>(entity);
                // open door if it is closed in case key is in inventory
                if (!door.open && inventory.canUnlockDoor(door.iid)) {
                    door.open = true;
                }

                if (door.open) {
                    switchLevel(game, ecs, door);
                    actionState.removeAction(Action::interact);
                    return ;
                }
                break ;
            }

            else if (entityCollider.type == ColliderType::item) {
                std::cout << "Item interaction" << std::endl;
                if (ecs.hasComponent<Key>(entity)) {
                    auto &key = ecs.getComponent<Key>(entity);
                    inventory.items.emplace_back(std::make_unique<Key>(key)); // and key to items
                    toRemove.push_back(entity);
                } else if (ecs.hasComponent<Heart>(entity)) {
                    auto &heart = ecs.getComponent<Heart>(entity);
                    inventory.items.emplace_back(std::make_unique<Heart>(heart));
                    toRemove.push_back(entity);
                } else if (ecs.hasComponent<JumpItem>(entity)) {
                    auto &jumpItem = ecs.getComponent<JumpItem>(entity);
                    inventory.items.emplace_back(std::make_unique<JumpItem>(jumpItem));
                    toRemove.push_back(entity);
                }
            }

            else if (entityCollider.type == ColliderType::save) {
                std::cout << "savepoint interaction" << std::endl;
                game.save();
            }

            else if (entityCollider.type == ColliderType::chest) {
                std::cout << "chest collision" << std::endl;
            }
        }
    }
    for (const auto item : toRemove) {
        game.removePersistently(item);
    }
}

void EntityInteractionSystem::switchLevel(Game& game, ecs::ECS &ecs, Door door) {
    // delete all textures except player and load new data from tilemap
    game.switchLevel(std::move(door.link));

    const auto player = game.getPlayer();
    auto &position = ecs.getComponent<Position>(player);
    auto &cameraPosition = ecs.getComponent<CameraPosition>(player);
    position->setPosition(door.linkPosition);
    cameraPosition->setPosition(door.linkPosition);
    ecs.getComponent<RespawnPoint>(player) = {door.linkPosition};
}
