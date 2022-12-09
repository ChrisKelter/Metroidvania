//
// Created by Kristina Magnussen on 08.12.2022
//

#pragma once

#include "Builder.h"
#include <SFML/Graphics.hpp>
#include "../TextureManager.h"

class MenuBuilder : public Builder {
  public:
    ecs::EntityId build(sf::Vector2f position, sf::Vector2f scale);
    MenuBuilder(ecs::ECS &ecs, TextureManager &textureManager);

  private:
    TextureManager &_textureManager;

};




