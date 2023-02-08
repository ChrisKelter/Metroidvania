//
// Created by Kristina Magnussen on 08.01.2023
//

#include "Minimap.h"

// TODO: similar to debug system?
Minimap::Minimap(const ecs::EntityId map, const sf::Vector2f &position, const sf::Vector2f &size,
                 const std::vector<TextureTile> tiles)
    : map(map), tiles(tiles)
{
    const auto borderWidth = 2;
    mapWindow = sf::RectangleShape(size);
    mapWindow.setFillColor(sf::Color::Transparent);
    mapWindow.setSize(size);
    mapWindow.setPosition(position);
    mapWindow.setOutlineThickness(borderWidth);
    createMinimapBlocks();
    
}

// TODO: scale to size of minimap window, maybe use a view for that?
// TODO: add entities
void Minimap::createMinimapBlocks()
{
    for (const auto &tile : tiles) {
        const auto colliderType = tile.colliderType;

        sf::RectangleShape shape({tile.size.x, tile.size.y});
        shape.setPosition(tile.position.x, tile.position.y);

        sf::Color color;
        switch (colliderType) {
        case ColliderType::ground:
            color = sf::Color::Blue;
            break;
        case ColliderType::ladder:
            color = sf::Color::Yellow;
            break;
        case ColliderType::door:
            color = sf::Color::Yellow;
            break;
        case ColliderType::save:
            color = sf::Color::Yellow;
            break;
        case ColliderType::chest:
            color = sf::Color::Yellow;
            break;
        default:
            break;
        }
        shape.setFillColor(color);
        minimapBlocks.push_back(shape);
    }
}

void Minimap::update(const ecs::ECS &ecs)
{
    auto &state = ecs.getComponent<MinimapState>(map);
    if (state == MinimapState::visible) {
        mapWindow.setFillColor(sf::Color::White);
        mapWindow.setOutlineColor(sf::Color::Black);
    }
}

void Minimap::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    target.draw(mapWindow, states);
    for (auto block : minimapBlocks) {
            target.draw(block, states);
        } 
}
