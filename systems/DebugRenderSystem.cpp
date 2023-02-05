//
// Created by Oskar Neuhuber on 11.12.22.
//

#include "DebugRenderSystem.h"
#include "../components/components.h"
void DebugRenderSystem::update(sf::RenderWindow &window, bool debug)
{
    if (!debug)
        return;

    for (const auto &item : entities) {
        const auto collider = getComponent<Collider>(item);

        const auto bounds = collider->getGlobalBounds();

        sf::RectangleShape shape({bounds.width, bounds.height});
        shape.setPosition(bounds.left, bounds.top);

        sf::Color color;
        switch (collider.type) {
        case ColliderType::player:
            color = sf::Color::Red;
            break;
        case ColliderType::ground:
            color = sf::Color::White;
            break;
        case ColliderType::ladder:
            color = sf::Color::Green;
            break;
        case ColliderType::projectile:
            color = sf::Color::Yellow;
            break;
        case ColliderType::none:
            color = sf::Color::Magenta;
            break;
        case ColliderType::door:
            color = sf::Color::Green;
            break;
        case ColliderType::item:
            color = sf::Color::Green;
            break ;
        case ColliderType::save:
            color = sf::Color::Green;
            break;
        case ColliderType::chest:
            color = sf::Color::Green;
            break;
        }

        shape.setFillColor(sf::Color::Transparent);
        shape.setOutlineColor(color);
        shape.setOutlineThickness(1);
        window.draw(shape);
    }
}
