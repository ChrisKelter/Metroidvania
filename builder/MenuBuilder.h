//
// Created by Kristina Magnussen on 08.12.2022
//

#pragma once

#include "Builder.h"
#include <SFML/Graphics.hpp>
#include "../components/components.h"
#include "../components/MenuWindow.h"

class MenuBuilder : public Builder {
  public:
    ecs::EntityId build();
    MenuBuilder(ecs::ECS &ecs);


};




