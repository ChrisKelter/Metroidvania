//
// Created by Oskar Neuhuber on 04.12.22.
//

#include "BoundsSystem.h"
#include "../components/components.h"
void BoundsSystem::update(const sf::Vector2f levelSize) {
    const auto bounds = sf::FloatRect{sf::Vector2f{0, 0}, levelSize};

    for (const auto &item : entities){
        const auto &position = getComponent<Position>(item);
        auto &health = getComponent<Health>(item);
        if (!bounds.contains(position->getPosition())) {
            health.current = 0;
        }
    }
}
