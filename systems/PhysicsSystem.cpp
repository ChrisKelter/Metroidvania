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
        /*if (physics.force.y == 0) {
            actionState.removeAction(Action::jump);
            actionState.removeAction(Action::doubleJump);
            std::cout << "JUMP END" << std::endl;
        }*/

        //doubleJump timer
        if (physics.currentDoubleJumpTimer > sf::Time::Zero) {
            physics.currentDoubleJumpTimer -= dt;
        }

        if (physics.force.y == 0 && collisionState.groundCollision) {
            actionState.removeAction(Action::jump);
            actionState.removeAction(Action::doubleJump);
        }
    }
}
