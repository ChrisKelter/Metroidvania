//
// Created by Kristina Magnussen on 09.12.2022
//

#include "MenuSystem.h"


void MenuSystem::render(sf::RenderWindow &window, ecs::EntityId menu)
{   
    
    auto currentView = window.getView();
    
    /*
    auto &menuGraphical = getComponent<MenuGraphical>(menu);
    window.setView(menuGraphical.view);
    */
    // TODO fix hardcoded view – use the one from MenuGraphical instead

    // TODO: hier über menu graphicals iterieren! 
    
    (void) menu;
    
    sf::View view;
    view.setSize(1000, 600);
    view.setCenter(500, 300);
    window.setView(view);
    

    for (auto entity : entities) {
        const auto &element = getComponent<std::unique_ptr<MenuElement>>(entity);
        window.draw(*element);
    }
    window.setView(currentView);

}


void MenuSystem::update(const ecs::ECS &ecs)
{
    for (auto entity : entities) {
        auto &menuElement = getComponent<std::unique_ptr<MenuElement>>(entity);
        menuElement->update(ecs); 
    }
}