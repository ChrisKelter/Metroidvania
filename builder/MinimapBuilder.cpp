//
// Created by Kristina Magnussen on 08.01.2023
//

#include "MinimapBuilder.h"

MinimapBuilder::MinimapBuilder(ecs::ECS &ecs) : Builder(ecs) {}

ecs::EntityId MinimapBuilder::build()
{
    ecs::EntityId minimap = ecs.createEntity(); 
    ecs.addComponent(minimap, MinimapState{MinimapState::visible}); 
    ecs.addComponent(minimap, MinimapGraphical{});

    auto &minimapGraphical = ecs.getComponent<MinimapGraphical>(minimap);
    std::unique_ptr<MinimapElement> minimapWindow =
        std::make_unique<Minimap>(minimap, minimapGraphical.minimapPosition, minimapGraphical.minimapSize);
    ecs.addComponent(minimap, std::move(minimapWindow));

    return minimap;
}

