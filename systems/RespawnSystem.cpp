//
// Created by Oskar Neuhuber on 04.12.22.
//

#include "RespawnSystem.h"
#include "../components/components.h"
void RespawnSystem::update()
{
    for (const auto &entity : entities) {
        Health &health = getComponent<Health>(entity);
        if (health.current > 0)
            continue;

        health.current = health.max;
        Position &position = getComponent<Position>(entity);
        RespawnPoint &respawnPoint = getComponent<RespawnPoint>(entity);
        position->setPosition(respawnPoint);
    }
}
