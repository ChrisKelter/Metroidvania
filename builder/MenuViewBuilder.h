//
// Created by Kristina Magnussen on 10.12.2022
//

#pragma once

#include "Builder.h"
#include <SFML/System/Vector2.hpp>
#include "../components/MenuWindow.h"

class MenuViewBuilder :public Builder{
public:
    void build(ecs::EntityId menu);
    MenuViewBuilder(ecs::ECS &ecs);
};