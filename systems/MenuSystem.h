//
// Created by Kristina Magnussen on 09.12.2022
//

#pragma once 

#include "../components/components.h"
#include "../ecs/ECS.h"
#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

class MenuSystem : public ecs::System {
  sf::View view;
  public:
    void update(const ecs::ECS &ecs);
    void render(sf::RenderWindow &window);
};

struct MenuElement : public sf::Drawable {
    virtual void update(const ecs::ECS& ecs) = 0;
};