//
// Created by Kristina Magnussen on 10.12.2022
//

#pragma once

#include "../components/MenuWindow.h"
#include "../components/components.h"
#include "../ecs/ECS.h"
#include "Builder.h"
#include <SFML/System/Vector2.hpp>
#include "../TextureManager.h"

class MenuViewBuilder : public Builder {
  public:
    void build(ecs::EntityId menu);
    MenuViewBuilder(ecs::ECS &ecs, TextureManager &textureManager);
  private:
    TextureManager &textureManager;
};