//
// Created by Kristina Magnussen on 10.12.2022
//

#include "MenuViewBuilder.h"


MenuViewBuilder::MenuViewBuilder(ecs::ECS &ecs) : Builder(ecs) {}

void MenuViewBuilder::build(ecs::EntityId menu)
{
    std::unique_ptr<MenuElement> menuWindow =
        std::make_unique<MenuWindow>(menu, sf::Vector2f{0, 0}, sf::Vector2f{200, 50});
    ecs.addComponent(ecs.createEntity(), std::move(menuWindow));
}