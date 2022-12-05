//
// Created by Oskar Neuhuber on 04.12.22.
//

#include "HudSystem.h"
void HudSystem::render(sf::RenderWindow &window)
{
    auto currentView = window.getView();
    window.setView(view);
    for (auto entity : entities) {
        const std::shared_ptr<HudElement> &element = getComponent<std::shared_ptr<HudElement>>(entity);
        window.draw(*element);
    }
    window.setView(currentView);
}

void HudSystem::update(const ecs::ECS &ecs)
{
    for (auto entity : entities) {
        auto &hudElement = getComponent<std::shared_ptr<HudElement>>(entity);
        hudElement->update(ecs);
    }
}
