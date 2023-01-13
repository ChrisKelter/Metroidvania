//
// Created by Kristina Magnussen on 08.12.2022
//

#pragma once

#include "Builder.h"
#include <SFML/Graphics.hpp>
#include "../components/components.h"
#include "../components/MenuWindow.h"
#include "../ecs/ECS.h"
#include <SFML/System/Vector2.hpp>
#include "../TextureManager.h"

class MenuBuilder : public Builder {
  public:
    ecs::EntityId build();
    MenuBuilder(ecs::ECS &ecs, TextureManager &textureManager);

  private:
    TextureManager &textureManager;
    void buildView(ecs::EntityId menu);
    void buildMain(ecs::EntityId menu); 
};



