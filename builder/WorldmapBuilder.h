//
// Created by Kristina Magnussen on 11.01.2023
//

#pragma once

#include "Builder.h"
#include <SFML/System/Vector2.hpp>
#include "../components/Worldmap.h"
#include "TileBuilder.h"
#include "../components/components.h"
#include "../ecs/ECS.h"
#include "../Tilemap.h"

class WorldmapBuilder :public Builder{
public:
    ecs::EntityId build(ecs::EntityId player);
    WorldmapBuilder(ecs::ECS &ecs);
    void addNewMap(ecs::EntityId worldmap, std::vector<sf::RectangleShape> minimapBlocks, int level); 
};