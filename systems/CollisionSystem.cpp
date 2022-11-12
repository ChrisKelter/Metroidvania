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

    auto collision = localizeCollision(playerCollider, groundCollider, 15);
    auto playerPosition = playerCollider->getPosition();
    if (collision == CollisionLocation::top) {
        std::cout << playerGravity.y << std::endl;
        // only set new position if gravity is greater than 0 (collision not previously detected)
        if (playerGravity.y > 0)
        {
            playerPosition.y = groundBounds.top - playerBounds.height;
            playerCollider->setPosition(playerPosition);
        }

        playerGravity.y = 0;
    }

    else {
        if (playerGravity.y < 10) {
            playerGravity.y += 0.001;
        }

        else {
            playerGravity.y = 10;
        }
    }

    if (collision == CollisionLocation::right) {
        playerPosition.x = groundBounds.left - playerBounds.width;
        playerCollider->setPosition(playerPosition);
    }

    else if (collision == CollisionLocation::left) {
        std::cout << "x pos: " << playerPosition.x << " new pos: " << groundBounds.left + groundBounds.width << std::endl;
        playerPosition.x = groundBounds.left + groundBounds.width;
        if (playerCollider->getScale().x < 0)
        {
            playerPosition.x += playerBounds.width;
        }
        playerCollider->setPosition(playerPosition);
    }

    else if (collision == CollisionLocation::bottom) {
        playerPosition.y = groundBounds.top + groundBounds.height;
        playerCollider->setPosition(playerPosition);
    }

    // if no collision detected finished
    /*if (!playerBounds.intersects(groundBounds))
    {
        playerGravity.y = 10;
        return ;
    }*/

    // localize collision
    /*if (Util::greaterEquals(playerBounds.top +  playerBounds.height, groundBounds.top, 1)) {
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
    }*/

    return ;
}

CollisionLocation CollisionSystem::localizeCollision(const Collider &a, const Collider &b, float offset)
{
    auto aGlobalBounds = a->getGlobalBounds();
    auto bGlobalBounds = b->getGlobalBounds();

    /*sf::FloatRect  aTopRect(aGlobalBounds.left, aGlobalBounds.top, aGlobalBounds.width, offset);
    sf::FloatRect  aLeftRect(aGlobalBounds.left, aGlobalBounds.top, offset, aGlobalBounds.height);
    sf::FloatRect  aRightRect(aGlobalBounds.left + aGlobalBounds.width - offset, aGlobalBounds.top, offset, aGlobalBounds.height);
    sf::FloatRect  aBottomRect(aGlobalBounds.left, aGlobalBounds.top + aGlobalBounds.height - offset, aGlobalBounds.width, offset);

    sf::FloatRect  bTopRect(bGlobalBounds.left, bGlobalBounds.top, bGlobalBounds.width, offset);
    sf::FloatRect  bLeftRect(bGlobalBounds.left, bGlobalBounds.top, offset, bGlobalBounds.height);
    sf::FloatRect  bRightRect(bGlobalBounds.left + bGlobalBounds.width - offset, bGlobalBounds.top, offset, bGlobalBounds.height);
    sf::FloatRect  bBottomRect(bGlobalBounds.left, bGlobalBounds.top + bGlobalBounds.height - offset, bGlobalBounds.width, offset);


    if (aBottomRect.intersects(bTopRect)) {
        return true;
    }

    else if (aBottomRect.intersects(bTopRect) && aRightRect.intersects(bLeftRect)) {
        return true;
    }

    else if (aBottomRect.intersects(bTopRect) && aLeftRect.intersects(bRightRect)) {
        return true;
    }*/

    sf::FloatRect bTop(bGlobalBounds.left, bGlobalBounds.top, bGlobalBounds.width, offset);
    sf::FloatRect bBottom(bGlobalBounds.left, bGlobalBounds.top + bGlobalBounds.height - offset, bGlobalBounds.width, offset);
    sf::FloatRect bLeft(bGlobalBounds.left, bGlobalBounds.top + offset, offset, bGlobalBounds.height - (2*offset));
    sf::FloatRect bRight(bGlobalBounds.left + bGlobalBounds.width - offset, bGlobalBounds.top + offset, offset, bGlobalBounds.height - (2*offset));

    bool topIntersection = aGlobalBounds.intersects(bTop);
    bool bottomIntersection = aGlobalBounds.intersects(bBottom);
    bool rightIntersection = aGlobalBounds.intersects(bLeft);
    bool leftIntersection = aGlobalBounds.intersects(bRight);

    if (topIntersection && !leftIntersection && !rightIntersection) {
        std::cout << "collision top" << std::endl;
        return CollisionLocation::top;
    }

    else if (bottomIntersection && !leftIntersection && !rightIntersection) {
        std::cout << "collision bottom" << std::endl;
        return CollisionLocation::bottom;
    }

    else if (leftIntersection) {
        std::cout << "collision left" << std::endl;
        return CollisionLocation::left;
    }

    else if (rightIntersection) {
        std::cout << "collision right" << std::endl;
        return CollisionLocation::right;
    }

    return CollisionLocation::no;
}
