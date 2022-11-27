//
// Created by chris on 27.11.2022.
//

#include "PhysicsSystem.h"

void PhysicsSystem::update(sf::Time dt)
{
    for (auto entity : entities) {
        auto &velocity = getComponent<Velocity>(entity);
        auto &physics = getComponent<Physics>(entity);

        // v = a * dt
        velocity.x = (physics.force.x / physics.mass) * dt.asSeconds() * 1000.0f;

        // gravity
        float fG = physics.mass * 9.81f;

        // v of jump
        float fJ = std::min(physics.force.y + fG, fG);    // max fall down force
        velocity.y = (fJ / physics.mass) * dt.asSeconds() * 1000.0f;

        // breaking force
        if (physics.force.y < 0) {
            float fB = physics.acceleration.y * physics.mass;
            physics.force.y = std::min(physics.force.y + fB, 0.0f); // new force after iteration
            std::cout << "f y: " << physics.force.y << std::endl;
        }

    }
}