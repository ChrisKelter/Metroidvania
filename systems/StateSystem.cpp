//
// Created by Oskar Neuhuber on 12.11.22.
//

#include "StateSystem.h"
void StateSystem::update(const sf::Time dt, const ecs::ECS &ecs)
{
    for (auto entity : entities) {
        auto &stateMachine = getComponent<StateMachine>(entity);
        stateMachine.update(ecs, dt);
    }
}
