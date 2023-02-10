//
// Created by Kristina Magnussen on 08.01.2023
//

#include "MinimapSystem.h"


void MinimapSystem::render(sf::RenderWindow &window)
{
    auto currentView = window.getView();
    view.reset(sf::FloatRect(0.f, 0.f, 1000, 600));
    view.setViewport(sf::FloatRect(0.57f, 0.05f, 0.4f, 0.4f));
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