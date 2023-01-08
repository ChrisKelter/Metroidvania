//
// Created by Oskar Neuhuber on 04.12.22.
//

#include "RespawnSystem.h"
#include "../components/components.h"
void RespawnSystem::update()
{
    for (const auto &entity : entities) {
        auto &health = getComponent<Health>(entity);
        if (health.current > 0)
            continue;

        health.current = health.max;
        auto &position = getComponent<Position>(entity);
        const auto &respawnPoint = getComponent<RespawnPoint>(entity);
        position->setPosition(respawnPoint);
    }
}
