//
// Created by Kristina Magnussen on 08.12.2022
//

#pragma once

#include "Builder.h"

class MenuBuilder : public Builder {
  public:
    ecs::EntityId build();
    MenuBuilder(ecs::ECS &ecs);

};




