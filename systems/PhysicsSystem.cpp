//
// Created by chris on 27.11.2022.
//

#include "PhysicsSystem.h"

void PhysicsSystem::update(sf::Time dt)
{
    for (auto entity : entities) {
        auto &velocity = getComponent<Velocity>(entity);
        auto &physics = getComponent<Physics>(entity);
        auto &action = getComponent<Action>(entity);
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





        /*
        // gravity
        float fG = physics.mass * 9.81f;

        // v of jump
        float fJ = std::min(physics.force.y + fG, 100*fG); // max fall down force
        velocity.y = (fJ / physics.mass) * dt.asSeconds() * 1000.0f;

        // breaking force
        if (!collisionState.groundCollision) {
            std::cout << "physic coll" << std::endl;
            //float fB = physics.acceleration.y * physics.mass;
            physics.force.y = std::min(physics.force.y + fG, 1000.0f); // new force after iteration
        }*/

        //update action in case of jumps
        updateAction(action, physics);
    }
}

void PhysicsSystem::updateAction(Action &action, Physics physics)
{
    if (physics.force.y == 0) {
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
        case Action::none:
            break ;
        }
    }
}