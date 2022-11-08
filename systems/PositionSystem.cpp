//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "PositionSystem.h"
#include "../components/components.h"

void PositionSystem::update(sf::Time dt)
{
    for (auto entity : entities) {
        const auto &velocity = getComponent<Velocity>(entity);
        const auto &gravity = getComponent<Gravity>(entity);
        auto &transformable = getComponent<Position>(entity);
        auto position = transformable->getPosition();
        position += (velocity + gravity) * dt.asSeconds() * 10.0f;
        transformable->setPosition(position);
    }
}
