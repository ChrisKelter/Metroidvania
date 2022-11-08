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

    auto &player_position = getComponent<Position>(*player);
    auto player_collider = getComponent<Collider>(*player);
    auto &player_gravity = getComponent<Gravity>(*player);
    bool floorCollision = false;


    for (auto const &entity : entities) {
        if (entity == *player)
        {
            continue ;
        }


        auto collider = getComponent<Collider>(entity);

        switch (collider.type) {
        case ColliderType::ground:
            floorCollision = handle_floor_collision(collider, player_position, player_collider);
            break ;
        case ::player:
            break;
        case ceiling:
            break;
        case wall:
            break;
        }
    }

    if (floorCollision) {
        player_gravity.y = 0;
    } else {
        player_gravity.y = 10;
    }

}

bool CollisionSystem::handleGroundCollision(const Collider &groundCollider, const Collider &playerCollider)
{
    auto playerBounds = playerCollider->getGlobalBounds();
    auto groundBounds = groundCollider->getGlobalBounds();

    // if no collision detected finished
    /*if (!playerBounds.intersects(floorBounds))
    {
        return false;
    }*/

    // localize collision
    if (playerBounds.top +  playerBounds.height > groundBounds.top) {
        auto playerPosition = playerCollider->getPosition();
        playerPosition.y = groundBounds.top - playerBounds.height;
        return true;
    }

    return false;
}
