//
// Created by Kristina Magnussen on 11.01.2023
//

#include "WorldmapBuilder.h"

WorldmapBuilder::WorldmapBuilder(ecs::ECS &ecs) : Builder(ecs) {}

ecs::EntityId WorldmapBuilder::build(ecs::EntityId player)
{
    // TODO: create minimap outside of build
    ecs::EntityId worldmap = ecs.createEntity();
    ecs.addComponent(worldmap, WorldmapState{WorldmapState::visible});
    ecs.addComponent(worldmap, Submaps{});

    std::unique_ptr<WorldmapElement> worldmapWindow = std::make_unique<Worldmap>(player);
    ecs.addComponent(worldmap, std::move(worldmapWindow));

    return worldmap;
}

bool WorldmapBuilder::hasSubmap(ecs::EntityId worldmap, int level)
{
    auto &submabComponent = ecs.getComponent<Submaps>(worldmap);
    return submabComponent.submaps.contains(level);
}

/*
void WorldmapBuilder::addSubmap(ecs::EntityId worldmap, const std::vector<TextureEntity> entities,
                                     const std::vector<TextureTile> tiles, int level)
{
    auto &submabComponent = ecs.getComponent<Submaps>(worldmap);
    std::vector<sf::RectangleShape> blocks;

    
    if (!(hasSubmap(level, worldmap))) {

        for (const auto &entity : entities) {
            const auto colliderType = entity.colliderType;

            sf::RectangleShape shape({entity.size.x, entity.size.y});
            shape.setPosition(entity.position.x, entity.position.y);

            sf::Color color;
            switch (colliderType) {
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
            blocks.push_back(shape);
        }

        for (const auto &tile : tiles) {
            sf::RectangleShape shape({tile.size.x, tile.size.y});
            shape.setPosition(tile.position.x, tile.position.y);
            shape.setFillColor(sf::Color::Black);
            blocks.push_back(shape);
        }   
    }
    submapComponent.minimapBlocks.insert(std::pair{level, blocks});
}
*/
