//
// Created by Oskar Neuhuber on 04.12.22.
//

#pragma once

#include "Builder.h"
#include <SFML/System/Vector2.hpp>

class HudBuilder :public Builder{
public:
    void build(ecs::EntityId player);
    HudBuilder(ecs::ECS &ecs);
};
