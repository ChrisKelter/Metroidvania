//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "PositionSystem.h"
#include "../components/components.h"

void PositionSystem::update(sf::Time dt)
{
    for (auto entity : entities) {
        auto &velocity = getComponent<Velocity>(entity);
        auto &transformable = getComponent<Position>(entity).transformable;
        auto position = transformable->getPosition();
        position += velocity * dt.asSeconds() * 10.0f;
        transformable->setPosition(position);
    }
}
