//
// Created by Kristina Magnussen on 11.02.2023
//

#include "WorldmapSystem.h"


void WorldmapSystem::render(sf::RenderWindow &window)
{
    auto currentView = window.getView();
    view.reset(sf::FloatRect(0.f, 0.f, 1000, 600));
    window.setView(view); 

    for (auto entity : entities) { 
       
        const auto &element = getComponent<std::unique_ptr<WorldmapElement>>(entity);    
        window.draw(*element);

    }
    window.setView(currentView);
}

void WorldmapSystem::update(const ecs::ECS &ecs)
{
    for (auto entity : entities) {
        auto &element = getComponent<std::unique_ptr<WorldmapElement>>(entity);
        element->update(ecs);
    }
}
