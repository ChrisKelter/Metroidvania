//
// Created by Kristina Magnussen on 08.01.2023
//

#include "Minimap.h"


Minimap::Minimap(const ecs::EntityId map, const sf::Vector2f &position,
                       const sf::Vector2f &size, const std::vector<TextureTile>& tiles)
    : map(map)
{
    mapWindow = sf::RectangleShape(size);
    mapWindow.setFillColor(sf::Color::Transparent);
    mapWindow.setSize(size);
    mapWindow.setPosition(position);
}

void Minimap::update(const ecs::ECS &ecs)
{
    auto &state = ecs.getComponent<MinimapState>(map);
    if (state == MinimapState::visible) {
        mapWindow.setFillColor(sf::Color::White);
    }
}

void Minimap::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    target.draw(mapWindow, states);
}
