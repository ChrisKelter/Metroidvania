//
// Created by Kristina Magnussen on 08.01.2023
//

#include "MinimapBuilder.h"

MinimapBuilder::MinimapBuilder(ecs::ECS &ecs) : Builder(ecs) {}

ecs::EntityId MinimapBuilder::build(const ecs::EntityId player, const std::vector<TextureTile> collisions, const std::vector<TextureEntity> entities)
{
    ecs::EntityId minimap = ecs.createEntity(); 
 
    std::unique_ptr<MinimapElement> minimapWindow =
        std::make_unique<Minimap>(player, collisions, entities);
    ecs.addComponent(minimap, std::move(minimapWindow));

    return minimap;
}

