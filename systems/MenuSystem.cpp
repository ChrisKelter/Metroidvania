//
// Created by Kristina Magnussen on 09.12.2022
//

#include "MenuSystem.h"


void MenuSystem::render(sf::RenderWindow &window, ecs::EntityId menu)
{   
    
    auto currentView = window.getView();
    
    auto &menuGraphical = getComponent<MenuGraphical>(menu);
    window.setView(menuGraphical.view);

    for (auto entity : entities) {
        const auto &elements = getComponent<std::vector<std::unique_ptr<MenuElement>>>(entity);
        for (auto &element: elements) {
            window.draw(*element);
        }
    }
    window.setView(currentView);

}


void MenuSystem::update(const ecs::ECS &ecs)
{
    for (auto entity : entities) {
        const auto &elements = getComponent<std::vector<std::unique_ptr<MenuElement>>>(entity);
        for (auto &element: elements) {
            element->update(ecs); 
        }
    }
}
