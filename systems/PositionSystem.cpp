//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "PositionSystem.h"
#include "../components/components.h"

void PositionSystem::update(sf::Time dt)
{
    for (auto entity : entities) {
        auto &velocity = getComponent<Velocity>(entity);
        auto &position = getComponent<Position>(entity);
        position += velocity * dt.asSeconds() * 10.0f;
    }
}
