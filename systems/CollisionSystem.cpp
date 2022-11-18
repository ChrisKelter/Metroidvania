//
// Created by chris on 08.11.2022.
//

#include "CollisionSystem.h"
void CollisionSystem::update()
{
    auto player = std::find_if(entities.begin(), entities.end(), [this](const ecs::EntityId & obj) {
        return getComponent<Collider>(obj).type == ColliderType::player;});
    if (player == entities.end()) {
        // std::cout << "Value not found\n";
        return ;
    }

    auto playerCollider = getComponent<Collider>(*player);
    auto &playerGravity = getComponent<Gravity>(*player);
    auto &playerVelocity = getComponent<Velocity>(*player);

    for (auto const &entity : entities) {
        if (entity == *player)
        {
            continue ;
        }


        auto collider = getComponent<Collider>(entity);

        switch (collider.type) {
        case ColliderType::ground:
            handleGroundCollision(collider, playerCollider, playerGravity, playerVelocity);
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
void CollisionSystem::handleGroundCollision(const Collider &groundCollider, const Collider &playerCollider, Gravity &playerGravity, Velocity &playerVelocity)
{
    auto playerBounds = playerCollider->getGlobalBounds();
    auto groundBounds = groundCollider->getGlobalBounds();

    auto collision = localizeCollision(playerCollider, groundCollider, 15);
    auto playerPosition = playerCollider->getPosition();

    // handle collision
    if (collision == CollisionLocation::top) {
        // only set new position if gravity is greater than 1 (collision not previously detected)
        if (playerGravity.y > 1)
        {
            playerPosition.y = groundBounds.top - playerBounds.height;
        }
        playerGravity.y = 0;
    }

    else {
        // add small amount of gravity if no collision detected
        playerGravity.y = playerGravity.y < 10 ? playerGravity.y + 0.001 : 10;
    }

    // handle left, right and bottom collision
    if (collision == CollisionLocation::right) {
        playerPosition.x = groundBounds.left - playerBounds.width;
    }

    else if (collision == CollisionLocation::left) {
        playerPosition.x = groundBounds.left + groundBounds.width;
        // if player walking to the left the width of the player needs to be added because of mirroring
        if (playerCollider->getScale().x < 0)
        {
            playerPosition.x += playerBounds.width;
        }
    }

    // if collision to the bottom the velocity need to be set to 0 in case of a jump
    else if (collision == CollisionLocation::bottom) {
        playerPosition.y = groundBounds.top + groundBounds.height;
        playerVelocity.y = 0;
    }

    playerCollider->setPosition(playerPosition);
}

/**
 * Determines the location of an collision. The location can be: no, left, right, top or bottom
 * @param a entity (eg. player)
 * @param b entity (eg. ground)
 * @param offset max. overlap of an entity
 * @return location of collision
 */
CollisionLocation CollisionSystem::localizeCollision(const Collider &a, const Collider &b, float offset)
{
    auto aGlobalBounds = a->getGlobalBounds();
    auto bGlobalBounds = b->getGlobalBounds();

    // helper rects (- = bTop and bBottom; | = bLeft and bRight)
    // ------
    // |    |
    // |    |
    // -----
    sf::FloatRect bTop(bGlobalBounds.left, bGlobalBounds.top, bGlobalBounds.width, offset);
    sf::FloatRect bBottom(bGlobalBounds.left, bGlobalBounds.top + bGlobalBounds.height - offset, bGlobalBounds.width, offset);
    sf::FloatRect bLeft(bGlobalBounds.left, bGlobalBounds.top + offset, offset, bGlobalBounds.height - (2*offset));
    sf::FloatRect bRight(bGlobalBounds.left + bGlobalBounds.width - offset, bGlobalBounds.top + offset, offset, bGlobalBounds.height - (2*offset));

    bool topIntersection = aGlobalBounds.intersects(bTop);
    bool bottomIntersection = aGlobalBounds.intersects(bBottom);
    bool rightIntersection = aGlobalBounds.intersects(bLeft);
    bool leftIntersection = aGlobalBounds.intersects(bRight);

    // only collision to top
    if (topIntersection && !leftIntersection && !rightIntersection) {
        return CollisionLocation::top;
    }

    // only collision to bottom
    else if (bottomIntersection && !leftIntersection && !rightIntersection) {
        return CollisionLocation::bottom;
    }

    // collision to the left exists
    else if (leftIntersection) {
        return CollisionLocation::left;
    }

    // collision to the right exists
    else if (rightIntersection) {
        return CollisionLocation::right;
    }

    return CollisionLocation::no;
}
