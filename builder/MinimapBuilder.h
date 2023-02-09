//
// Created by Kristina Magnussen on 08.01.2023
//

#pragma once

#include "Builder.h"
#include <SFML/System/Vector2.hpp>
#include "../components/Minimap.h"
#include "TileBuilder.h"
#include "../components/components.h"
#include "../ecs/ECS.h"
#include "../Tilemap.h"

class MinimapBuilder :public Builder{
public:
    ecs::EntityId build(const ecs::EntityId player, std::vector<TextureTile> collisions, const std::vector<TextureEntity> entities);
    MinimapBuilder(ecs::ECS &ecs);
};