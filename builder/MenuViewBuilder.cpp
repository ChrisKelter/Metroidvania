//
// Created by Kristina Magnussen on 10.12.2022
//

#include "MenuViewBuilder.h"

MenuViewBuilder::MenuViewBuilder(ecs::ECS &ecs, TextureManager &textureManager) : Builder(ecs), textureManager(textureManager) {}

void MenuViewBuilder::build(ecs::EntityId menu)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/Window.png");
    std::unique_ptr<MenuElement> menuWindow =
        std::make_unique<MenuWindow>(menu, sf::Vector2f{150, 230}, sf::Vector2f{600, 500}, bgTexture);
    ecs.addComponent(ecs.createEntity(), std::move(menuWindow));
}