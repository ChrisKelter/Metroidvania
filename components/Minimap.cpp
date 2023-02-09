//
// Created by Kristina Magnussen on 08.01.2023
//

#include "Minimap.h"

Minimap::Minimap(const ecs::EntityId map, const ecs::EntityId player, const sf::Vector2f &position, const sf::Vector2f &size,
                 const std::vector<TextureTile> tiles, const std::vector<TextureEntity> entities)
    : map(map), player(player), tiles(tiles), entities(entities)
{
    // TODO: fix size of rectangle
    const auto borderWidth = 2;
    mapWindow = sf::RectangleShape(size);
    mapWindow.setFillColor(sf::Color::Transparent);
    mapWindow.setSize(size);
    mapWindow.setPosition(position);
    mapWindow.setOutlineThickness(borderWidth);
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
        //mapWindow.setFillColor(sf::Color::White);
        //mapWindow.setOutlineColor(sf::Color::Black);

        auto &transformable = ecs.getComponent<Position>(player); 
        auto position = transformable->getPosition();
        // TODO: player position is offset in a weird way, fix this 
        playerShape.setPosition(position.x - 30, position.y - 240);
    }
}

void Minimap::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    target.draw(mapWindow, states);
    for (auto block : minimapBlocks) {
            target.draw(block, states);
        } 
    target.draw(playerShape); 
}
