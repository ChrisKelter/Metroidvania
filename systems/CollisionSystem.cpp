//
// Created by chris on 08.11.2022.
//

#include "CollisionSystem.h"
void CollisionSystem::update()
{
    auto player = std::find_if(entities.begin(), entities.end(), [this](const ecs::EntityId & obj) {
        return getComponent<Collider>(obj).type == ColliderType::player;});
    if (player == entities.end()) {
        std::cout << "Value not found\n";
        return ;
    }

    auto playerCollider = getComponent<Collider>(*player);
    auto &playerGravity = getComponent<Gravity>(*player);

    for (auto const &entity : entities) {
        if (entity == *player)
        {
            continue ;
        }


        auto collider = getComponent<Collider>(entity);

        switch (collider.type) {
        case ColliderType::ground:
            handleGroundCollision(collider, playerCollider, playerGravity);
            break ;
        case ::player:
            break;
        case ceiling:
            break;
        case wall:
            break;
        }
    }
}
void CollisionSystem::handleGroundCollision(const Collider &groundCollider, const Collider &playerCollider, Gravity &playerGravity)
{
    auto playerBounds = playerCollider->getGlobalBounds();
    auto groundBounds = groundCollider->getGlobalBounds();

    // if no collision detected finished
    /*if (!playerBounds.intersects(floorBounds))
    {
        return false;
    }*/

    // localize collision
    if (Util::greaterEquals(playerBounds.top +  playerBounds.height, groundBounds.top, 1)) {
        if (Util::greater(playerGravity.y, 0.0, 0.01)) {
            // only set new position if gravity is greater than 0 (collision not previously detected)
            auto playerPosition = playerCollider->getPosition();
            playerPosition.y = groundBounds.top - playerBounds.height;
            playerCollider->setPosition(playerPosition);
            playerGravity.y = 0;
        }

        return ;
    }

    else {
        playerGravity.y = 10;
    }

    return ;
}
