//
// Created by Kristina Magnussen on 08.12.2022
//

#pragma once

#include "Builder.h"
#include <SFML/Graphics.hpp>
#include "../components/components.h"
#include "../components/MenuComponent.h"
#include "../components/MenuGraphical.h"
#include "../components/InventoryWindow.h"
#include "../ecs/ECS.h"
#include <SFML/System/Vector2.hpp>
#include "../TextureManager.h"

class MenuBuilder : public Builder {
  public:
    ecs::EntityId build(ecs::EntityId player);
    MenuBuilder(ecs::ECS &ecs, TextureManager &textureManager);

  private:
    TextureManager &textureManager;
    void buildPauseMenu(ecs::EntityId menu);
    void buildMain(ecs::EntityId menu); 
    void buildGameWon(ecs::EntityId menu); 
    void buildGameLost(ecs::EntityId menu); 
    void buildStats(ecs::EntityId menu, ecs::EntityId player); 
};



