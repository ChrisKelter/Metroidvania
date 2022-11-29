//
// Created by Oskar Neuhuber on 12.11.22.
//

#include "StateSystem.h"
void StateSystem::update(sf::Time dt)
{
    for (auto entity : entities) {
        auto &stateMachine = getComponent<StateMachine>(entity);
        stateMachine.update(*this, dt);
    }
}
