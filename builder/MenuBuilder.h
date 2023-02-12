//
// Created by Kristina Magnussen on 08.12.2022
//

#pragma once

#include "../components/InventoryWindow.h"
#include "../components/MenuComponent.h"
#include "../components/MenuGraphical.h"
#include "../components/components.h"
#include "../ecs/ECS.h"
#include "../manager/TextureManager.h"
#include "Builder.h"
#include <SFML/Graphics.hpp>
#include <SFML/System/Vector2.hpp>

class MenuBuilder : public Builder {
  public:
    ecs::EntityId build();
    MenuBuilder(ecs::ECS &ecs, TextureManager &textureManager);

  private:
    TextureManager &textureManager;
    std::unique_ptr<MenuElement> buildPauseMenu(ecs::EntityId menu);
    std::unique_ptr<MenuElement> buildMain(ecs::EntityId menu);
    std::unique_ptr<MenuElement> buildGameWon(ecs::EntityId menu);
    std::unique_ptr<MenuElement> buildGameLost(ecs::EntityId menu);
    std::unique_ptr<MenuElement> buildStats(ecs::EntityId menu);
};



