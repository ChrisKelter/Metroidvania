//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "PositionSystem.h"

void PositionSystem::update(sf::Time dt)
{
    for (auto entity : entities) {
        auto velocity = getComponent<Velocity>(entity);
        auto &transformable = getComponent<Position>(entity);
        auto position = transformable->getPosition();
        auto collider = getComponent<Collider>(entity);
        position += velocity * dt.asSeconds();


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
    }
}

void PositionSystem::update2(sf::Time dt, std::vector<unsigned long> tiles, sf::RenderWindow &window)
{
    for (auto entity : entities) {
        auto velocity = getComponent<Velocity>(entity);
        auto &transformable = getComponent<Position>(entity);
        auto position = transformable->getPosition();
        auto collider = getComponent<Collider>(entity);
        auto &collisionState = getComponent<CollisionState>(entity);
        //position += velocity * dt.asSeconds(); old version

        auto deltaPosition = velocity * dt.asSeconds();
        handleCollision(collider, tiles, deltaPosition);

        collisionState.groundCollision = deltaPosition.y == 0;

        position.x += deltaPosition.x;
        position.y += deltaPosition.y;
        moveCamera(window, deltaPosition);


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
    }
}

void PositionSystem::handleCollision(const Collider& playerCollider, const std::vector<unsigned long>& tiles, sf::Vector2f &deltaPosition)
{
    auto playerXCollider = sf::FloatRect{playerCollider->getGlobalBounds()};
    playerXCollider.left += deltaPosition.x;

    auto playerYCollider = sf::FloatRect{playerCollider->getGlobalBounds()};
    playerYCollider.top += deltaPosition.y;

    for (auto tile : tiles) {
        auto tileCollider = getComponent<Collider>(tile);

        // collision on Y
        if (playerYCollider.intersects(tileCollider->getGlobalBounds())) {
            deltaPosition.y = 0;
            std::cout << "col y" << std::endl;
        }

        // collision on X
        if (playerXCollider.intersects(tileCollider->getGlobalBounds())) {
            deltaPosition.x = 0;
        }
    }
}

void PositionSystem::moveCamera(sf::RenderWindow &window, sf::Vector2f deltaPosition)
{
    // TODO: PositionSystem should get TileMap with global Bounds: right now set here
    sf::FloatRect globalBounds{0,0, 1500, 1000};

    sf::View view = window.getView();
    auto oldCenter = view.getCenter();
    auto newCenterX = oldCenter.x + deltaPosition.x;
    auto newCenterY = oldCenter.y + deltaPosition.y;
    auto maxDistanceToBound = view.getSize() / (float )2;

    std::cout << newCenterX << " : " << newCenterY << std::endl;

    if (newCenterX + maxDistanceToBound.x > globalBounds.width || newCenterX - maxDistanceToBound.x < 0) {
        deltaPosition.x = 0;
    }
    if (newCenterY - maxDistanceToBound.y > globalBounds.height || newCenterY - maxDistanceToBound.y < 0) {
        deltaPosition.y = 0;
    }

    view.move(deltaPosition);
    window.setView(view);
}
