//
// Created by chris on 27.11.2022.
//

#include "PhysicsSystem.h"
#include "../components/ActionState.h"

void PhysicsSystem::update(sf::Time dt)
{
    for (auto entity : entities) {
        auto &velocity = getComponent<Velocity>(entity);
        auto &physics = getComponent<Physics>(entity);
        auto &action = getComponent<Action>(entity);
        auto &actionState = getComponent<ActionState>(entity);
        auto &collisionState = getComponent<CollisionState>(entity);


        // v = a * dt
        velocity.x = (physics.force.x / physics.mass) * dt.asSeconds() * 1000.0f;

        // gravity
        float fG = physics.mass * 9.81f;

        if (collisionState.groundCollision) {
            velocity.y = 0;
        }

        velocity.y += ((physics.force.y + fG) / physics.mass) * dt.asSeconds() * 1000.0f;

        if (physics.jumpCurrentForceDuration >= physics.jumpForceDuration) {
            physics.force.y = 0;
        }
        else {
            physics.jumpCurrentForceDuration += dt;
        }


        //update action in case of jumps
        updateAction(action, physics, actionState);
    }
}

void PhysicsSystem::updateAction(Action &action, Physics physics, ActionState &actionState)
{
    if (physics.force.y == 0) {
        actionState.removeAction(Action::jump);
        switch (action) {
        case Action::jump:
            action = Action::none;
            break ;
        case Action::jumpLeft:
            action = Action::moveLeft;
            break ;
        case Action::jumpRight:
            action = Action::moveRight;
            break ;
        case Action::moveRight:
        case Action::moveLeft:
        case Action::attack:
        case Action::none:
        case Action::run:
            break ;
        }
    }
}
