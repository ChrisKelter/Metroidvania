//
// Created by Kristina Magnussen on 08.01.2023
//

#include "Minimap.h"

Minimap::Minimap(const ecs::EntityId map, const ecs::EntityId player, 
                 const std::vector<TextureTile> tiles, const std::vector<TextureEntity> entities)
    : map(map), player(player), tiles(tiles), entities(entities)
{
    
    mapWindow.setFillColor(sf::Color(255, 255, 255, 150));
    mapWindow.setSize({1000, 300});
    mapWindow.setPosition({0, 0});
    mapWindow.setOutlineThickness(-4);
    mapWindow.setOutlineColor(sf::Color::Black);

    createMinimapBlocks();
    createEntities(); 
    createPlayer(); 
    
}

void Minimap::createMinimapBlocks()
{
    for (const auto &tile : tiles) {
        sf::RectangleShape shape({tile.size.x, tile.size.y});
        shape.setPosition(tile.position.x, tile.position.y);
        shape.setFillColor(sf::Color::Black);
        minimapBlocks.push_back(shape);
    }
}

void Minimap::createEntities()
{
    for (const auto &entity : entities) {
        const auto colliderType = entity.colliderType;

        sf::RectangleShape shape({entity.size.x, entity.size.y});
        std::cout << entity.name << std::endl; 
        shape.setPosition(entity.position.x, entity.position.y);

        sf::Color color;
        switch (colliderType) {
        case ColliderType::ladder:
            color =  sf::Color(206, 127, 25);
            break;
        case ColliderType::door:
            color = sf::Color(206, 127, 25);
            break;
        case ColliderType::save:
            color = sf::Color(8, 217, 69);
            break;
        default:
            color = sf::Color::Transparent; 
            break;
        }
        shape.setFillColor(color);
        minimapBlocks.push_back(shape);
    }
}


void Minimap::createPlayer() {
    playerShape = sf::RectangleShape({32, 32});
    playerShape.setFillColor(sf::Color::Red); 
}


void Minimap::update(const ecs::ECS &ecs)
{
    auto &state = ecs.getComponent<MinimapState>(map);

    if (state == MinimapState::visible) {
        auto &transformable = ecs.getComponent<Position>(player); 
        auto position = transformable->getPosition();
        playerShape.setPosition(position.x / 2,  position.y / 2);
    }
}

void Minimap::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    target.draw(mapWindow, states);
    for (auto block : minimapBlocks) {
            target.draw(block, states);
        } 
    target.draw(playerShape, states); 
}
