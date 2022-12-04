//
// Created by Oskar Neuhuber on 04.12.22.
//

#pragma once

#include "../components/components.h"
#include "../ecs/ECS.h"
#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

class HudSystem : public ecs::System {
  ecs::ECS *ecs;
  sf::View view;
  public:
    void setEcs(ecs::ECS *system){this->ecs = system;}
    void update();
    void render(sf::RenderWindow &window);

    template <class T>
    T &findComponent( ecs::EntityId id) const
    {
        return ecs->getComponent<T>(id);
    }
};

struct HudElement : public sf::Drawable {
    virtual void update(HudSystem& hudSystem) = 0;
};
