//
// Created by Kristina Magnussen on 08.01.2023
//

#include "MinimapSystem.h"


void MinimapSystem::render(sf::RenderWindow &window)
{
    auto currentView = window.getView();
    window.setView(view);
    for (auto entity : entities) {
        const auto &element = getComponent<std::unique_ptr<MinimapElement>>(entity);
        window.draw(*element);
    }
    window.setView(currentView);
}


void MinimapSystem::update(const ecs::ECS &ecs)
{
    for (auto entity : entities) {
        auto &minimapElement = getComponent<std::unique_ptr<MinimapElement>>(entity);
        minimapElement->update(ecs);
    }
}