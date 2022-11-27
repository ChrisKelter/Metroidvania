//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "PositionSystem.h"


void PositionSystem::update2(sf::Time dt)
{
    for (auto entity : entities) {
        auto &velocity = getComponent<Velocity>(entity);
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

void PositionSystem::update(sf::Time dt)
{
    for (auto entity : entities) {
        auto &velocity = getComponent<Velocity>(entity);
        auto &gravity = getComponent<Gravity>(entity);
        auto &transformable = getComponent<Position>(entity);
        auto &action = getComponent<Action>(entity);
        auto position = transformable->getPosition();
        auto collider = getComponent<Collider>(entity);
        std::cout << "pos-vel: " << velocity.x << std::endl;
        position += (velocity + gravity) * dt.asSeconds() * 10.0f;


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


        if (action == Action::jump) {
            gravity.y = 10;
            handleJump(velocity, action);
        }

    }
}

void PositionSystem::handleJump(Velocity &velocity, Action &action)
{
    // velocity is negative: moving up
    if (velocity.y < 0) {
        velocity.y += 0.1;
    }

    // velocity is positive: stop moving up (let gravity do the rest)
    else {
        velocity.y = 0;
        action = Action::none;
    }

}
