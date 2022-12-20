//
// Created by Kristina Magnussen on 10.12.2022
//

#include "MenuViewBuilder.h"

MenuViewBuilder::MenuViewBuilder(ecs::ECS &ecs, TextureManager &textureManager) : Builder(ecs), textureManager(textureManager) {}

void MenuViewBuilder::build(ecs::EntityId menu)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/Window.png");
    const auto pauseTexture = textureManager.loadTexture("graphics/menu/Play_BTN.png"); 
    const auto exitTexture = textureManager.loadTexture("graphics/menu/Exit_BTN.png"); 
    std::unique_ptr<MenuElement> buttonPause =
        std::make_unique<MenuButton>(menu, sf::Vector2f{280, 340}, sf::Vector2f{100, 100}, pauseTexture);
    ecs.addComponent(ecs.createEntity(), std::move(buttonPause));
    std::unique_ptr<MenuElement> buttonExit =
        std::make_unique<MenuButton>(menu, sf::Vector2f{280, 500}, sf::Vector2f{200, 100}, exitTexture);
    ecs.addComponent(ecs.createEntity(), std::move(buttonExit));
    std::unique_ptr<MenuElement> menuWindow =
        std::make_unique<MenuWindow>(menu, sf::Vector2f{150, 230}, sf::Vector2f{600, 500}, bgTexture);
    ecs.addComponent(ecs.createEntity(), std::move(menuWindow));

}