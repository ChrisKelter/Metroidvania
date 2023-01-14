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
        deltaPosition = interpolationOfDeltaPosition(16.0f, deltaPosition);

        sf::Vector2f deltaPositionCorrection{deltaPosition.x, deltaPosition.y};
        if(collider.type == ColliderType::player) {
            handleCollision(collider, tiles, deltaPosition, deltaPositionCorrection);
        }
        collisionState.groundCollision = deltaPosition.y == 0;

        position.x += deltaPosition.x;    //instead of deltaPosition.x
        position.y += deltaPosition.y;    //instead of deltaPosition.y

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

    for (auto tile : tiles) {
        auto tileCollider = getComponent<Collider>(tile);
        if(tileCollider.type != ColliderType::ground)
                    continue;
        // collision on Y
        if (playerYCollider.intersects(tileCollider->getGlobalBounds())) {
            auto previousDeltaCorrection = deltaPositionCorrection.y;
            // calculation is wrong
            deltaPositionCorrection.y = calculateNewDeltaYPosition(tileCollider->getGlobalBounds(), playerYCollider, previousDeltaCorrection);

            //correction of collision for next check we have new collider and new deltaPosition
            //playerYCollider = sf::FloatRect{playerCollider->getGlobalBounds()};
            //playerYCollider.top += deltaPositionCorrection.y;   // replace with corrected position

            deltaPosition.y = 0;    // state that we have a collision
        }

        // collision on X
        if (playerXCollider.intersects(tileCollider->getGlobalBounds())) {
            // calculation is wrong...
            //deltaPositionCorrection.x = calculateNewDeltaXPosition(tileCollider, playerCollider, deltaPositionX, deltaPositionCorrection.x);
            deltaPositionCorrection.x = 0;
            deltaPosition.x = 0;
        }
    }

}


sf::Vector2f PositionSystem::interpolationOfDeltaPosition(float tileSize, sf::Vector2f deltaPosition)
{
    return {
        limitDeltaPosition(tileSize, deltaPosition.x),
        limitDeltaPosition(tileSize, deltaPosition.y)
    };
}

float PositionSystem::limitDeltaPosition(float tileSize, float deltaPosition)
{
    if (deltaPosition == 0) {
        return 0;
    }

    if (deltaPosition > 0) {
        return std::fmin(tileSize, deltaPosition);
    }

    else {
        return std::fmax(-1.0f * tileSize, deltaPosition);
    }
}


float PositionSystem::calculateNewDeltaYPosition(const sf::FloatRect & tileCollider, const sf::FloatRect & playerCollider, float delta) {
    if (delta > 0) {
        // down
        auto playerBottomY = playerCollider.top + playerCollider.height;
        auto diff = playerBottomY - tileCollider.top;
        return std::fmin(diff, delta);
    }

    else if (delta < 0) {
        // up
        auto tileBottomY = tileCollider.top + tileCollider.height;
        auto diff = tileBottomY - playerCollider.top;
        return std::fmax(diff, delta);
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

