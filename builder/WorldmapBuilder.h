//
// Created by Kristina Magnussen on 11.01.2023
//

#pragma once

#include "../Tilemap.h"
#include "../components/Worldmap.h"
#include "../components/components.h"
#include "../ecs/ECS.h"
#include "Builder.h"
#include "TileBuilder.h"
#include <SFML/System/Vector2.hpp>
#include "../Tilemap.h"

class WorldmapBuilder : public Builder {
  public:
    ecs::EntityId build(ecs::EntityId player);
    WorldmapBuilder(ecs::ECS &ecs);
    bool hasSubmap(ecs::EntityId worldmap, int level);
    void addSubmap(ecs::EntityId worldmap, const std::vector<TextureEntity>& entities, const std::vector<TextureTile>& tiles, int level);
};
