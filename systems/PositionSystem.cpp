//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "PositionSystem.h"

void PositionSystem::update(const ecs::ECS &ecs, sf::Time dt, const std::vector<ecs::EntityId>& tiles, ecs::EntityId playerId)
{
    auto &cameraPosition = ecs.getComponent<CameraPosition>(playerId);

    for (auto entity : entities) {
        auto velocity = getComponent<Velocity>(entity);
        auto &transformable = getComponent<Position>(entity);
        auto position = transformable->getPosition();
        auto collider = getComponent<Collider>(entity);
        auto &collisionState = getComponent<CollisionState>(entity);

        auto deltaPosition = velocity * dt.asSeconds();

        sf::Vector2f deltaPositionCorrection{};
        if(collider.type == ColliderType::player) {
            handleCollision(collider, tiles, deltaPosition, deltaPositionCorrection);
        }
        collisionState.groundCollision = deltaPosition.y == 0;

        position.x += deltaPosition.x + deltaPositionCorrection.x;
        position.y += deltaPosition.y + deltaPositionCorrection.y;


        auto scale = transformable->getScale();

        if (velocity.x > 0 && scale.x < 0) {
            scale.x *= -1;
            position.x -= collider->getGlobalBounds().width;
        }

        else if (velocity.x < 0 && scale.x > 0) {
            scale.x *= -1;
            position.x += collider->getGlobalBounds().width;
        }
        transformable->setPosition(position);
        transformable->setScale(scale);

        if (entity == playerId) {
            cameraPosition->move(deltaPosition);
        }
    }
}

void PositionSystem::handleCollision(const Collider& playerCollider, const std::vector<ecs::EntityId>& tiles, sf::Vector2f &deltaPosition, sf::Vector2f &deltaPositionCorrection)
{
    auto playerXCollider = sf::FloatRect{playerCollider->getGlobalBounds()};
    playerXCollider.left += deltaPosition.x;

    auto playerYCollider = sf::FloatRect{playerCollider->getGlobalBounds()};
    playerYCollider.top += deltaPosition.y;

    float deltaPositionX = deltaPosition.x;
    float deltaPositionY = deltaPosition.y;

    for (auto tile : tiles) {
        auto tileCollider = getComponent<Collider>(tile);
        if(tileCollider.type != ColliderType::ground)
                    continue;
        // collision on Y
        if (playerYCollider.intersects(tileCollider->getGlobalBounds())) {
            // deltas are to big (> 50) to correct them
            deltaPositionCorrection.y = calculateNewDeltaYPosition(tileCollider, playerCollider, deltaPositionY, deltaPositionCorrection.y);
            deltaPositionCorrection.y = 0;
            deltaPosition.y = 0;
        }

        // collision on X
        if (playerXCollider.intersects(tileCollider->getGlobalBounds())) {
            deltaPositionCorrection.x = calculateNewDeltaXPosition(tileCollider, playerCollider, deltaPositionX, deltaPositionCorrection.x);
            deltaPositionCorrection.x = 0;
            deltaPosition.x = 0;
        }
    }

}

float PositionSystem::calculateNewDeltaYPosition(const Collider& tileCollider, const Collider& playerCollider, float delta, float deltaCorrection) {
    if (delta == 0) {
        return 0;
    }

    auto tileBounds = tileCollider->getGlobalBounds();
    auto playerBounds = playerCollider->getGlobalBounds();
    playerBounds.top += delta;
    if (delta > 0) {
        // down
        auto playerBottom = playerBounds.top + playerBounds.height;
        auto diff = playerBottom - tileBounds.top;
        if (diff > delta) {
            return 0;   // delta is greater than of velocity
        }

        return deltaCorrection == 0 ? diff :  std::min(diff, deltaCorrection);
    }

    else if (delta < 0) {
        // up
        auto tileBottom = tileBounds.top + tileBounds.height;
        return deltaCorrection == 0 ? tileBottom - playerBounds.top : std::fmax(tileBottom - playerBounds.top, deltaCorrection);
    }
    return 0;
}

float PositionSystem::calculateNewDeltaXPosition(const Collider& tileCollider, const Collider& playerCollider, float delta, float deltaCorrection) {
    if (delta == 0) {
        return 0;
    }

    auto tileBounds = tileCollider->getGlobalBounds();
    auto playerBounds = playerCollider->getGlobalBounds();
    playerBounds.left += delta;
    if (delta > 0) {
        // right
        auto playerRight = playerBounds.left + playerBounds.width;
        return deltaCorrection == 0 ? playerRight - tileBounds.left : std::fmin(playerRight - tileBounds.left, deltaCorrection);
    }

    else if (delta < 0) {
        // left
        auto tileRight = tileBounds.left + tileBounds.width;
        return deltaCorrection == 0 ? tileRight - playerBounds.left : std::fmax(tileRight - playerBounds.left, deltaCorrection);
    }
    return 0;
}

