//
// Created by Oskar Neuhuber on 04.12.22.
//

#include "BoundsSystem.h"
#include "../components/components.h"
void BoundsSystem::update(const sf::RenderWindow &window) {
    const auto bounds = sf::FloatRect{sf::Vector2f{0, 0}, window.getView().getSize()};

    for (const auto &item : entities){
        Position &position = getComponent<Position>(item);
        Health &health = getComponent<Health>(item);
        if (!bounds.contains(position->getPosition())) {
            health.current = 0;
        }
    }
}
