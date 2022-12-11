//
// Created by Oskar Neuhuber on 11.12.22.
//

#include "DebugRenderSystem.h"
#include "../components/components.h"
void DebugRenderSystem::update(sf::RenderWindow &window) {
    for (const auto &item : entities){
        const auto collider = getComponent<Collider>(item);
        const auto bounds = collider->getGlobalBounds();


        sf::RectangleShape shape({bounds.width, bounds.height});
        shape.setPosition(bounds.left, bounds.top);

        sf::Color color;
        switch (collider.type) {
        case ColliderType::player:
            break;
        case ColliderType::wall:
            break;
        case ColliderType::ceiling:
            break;
        case ColliderType::ground:
            break;
        case ColliderType::none:
            break;
        }

        shape.setFillColor(sf::Color::Transparent);
        shape.setOutlineColor(sf::Color::White);
        shape.setOutlineThickness(1);
        window.draw(shape);
    }
}
