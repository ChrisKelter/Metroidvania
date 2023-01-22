//
// Created by Kristina Magnussen on 09.12.2022
//

#include "MenuSystem.h"


void MenuSystem::render(sf::RenderWindow &window)
{
    for (auto entity : entities) {
        const auto &element = getComponent<std::unique_ptr<MenuElement>>(entity);
        window.draw(*element);
    }
}


void MenuSystem::update(const ecs::ECS &ecs)
{
    for (auto entity : entities) {
        auto &menuElement = getComponent<std::unique_ptr<MenuElement>>(entity);
        menuElement->update(ecs);
    }
}
