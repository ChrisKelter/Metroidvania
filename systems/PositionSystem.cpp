//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "PositionSystem.h"

void PositionSystem::update(sf::Time dt)
{
    for (auto entity : entities) {
        auto &velocity = getComponent<Velocity>(entity);
        const auto &gravity = getComponent<Gravity>(entity);
        auto &transformable = getComponent<Position>(entity);
        auto &action = getComponent<Action>(entity);
        auto position = transformable->getPosition();
        position += (velocity + gravity) * dt.asSeconds() * 10.0f;
        transformable->setPosition(position);

        auto scale = transformable->getScale();

        if (velocity.x > 0 && scale.x < 0) {
            scale.x *= -1;
        }

        else if (velocity.x < 0 && scale.x > 0) {
            scale.x *= -1;
        }
        transformable->setScale(scale);


        if (action == Action::jump) {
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
