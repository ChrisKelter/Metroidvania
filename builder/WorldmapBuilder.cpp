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

    std::unique_ptr<WorldmapElement> worldmapWindow =
        std::make_unique<Worldmap>(player);
    ecs.addComponent(worldmap, std::move(worldmapWindow));
    
    return worldmap;
}

void WorldmapBuilder::addNewMap(ecs::EntityId worldmap, std::vector<sf::RectangleShape> minimapBlocks, int level)
{
    auto &worldmapElement = ecs.getComponent<std::unique_ptr<WorldmapElement>>(worldmap); 
    if (!worldmapElement->(hasSubmap(level))) {
        worldmapElement->addSubmap(minimapBlocks, level);
    }
     
}
