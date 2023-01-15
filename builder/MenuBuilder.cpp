//
// Created by Kristina Magnussen on 08.12.2022
//

#include "MenuBuilder.h"

MenuBuilder::MenuBuilder(ecs::ECS &ecs, TextureManager &textureManager)
    : Builder(ecs), textureManager(textureManager)
{
}

ecs::EntityId MenuBuilder::build()
{
    ecs::EntityId menu = ecs.createEntity();
    ecs.addComponent(menu, CurrentState{CurrentState::playing});
    ecs.addComponent(menu, MenuGraphical{});
    buildView(menu);
    return menu;
}

void MenuBuilder::buildView(ecs::EntityId menu)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/Window.png");
    const auto pauseTexture = textureManager.loadTexture("graphics/menu/Play_BTN_wide.png");
    const auto exitTexture = textureManager.loadTexture("graphics/menu/Exit_BTN.png");
    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);

    std::unique_ptr<MenuElement> buttonPause =
        std::make_unique<MenuButton>(menu, menuGraphical.pausePosition, menuGraphical.buttonSize, pauseTexture);
    menuGraphical.pauseButton.setSize(menuGraphical.buttonSize);
    menuGraphical.pauseButton.setPosition(menuGraphical.pausePosition);
    ecs.addComponent(ecs.createEntity(), std::move(buttonPause));
    std::unique_ptr<MenuElement> buttonExit =
        std::make_unique<MenuButton>(menu, menuGraphical.exitPosition, menuGraphical.buttonSize, exitTexture);
    menuGraphical.exitButton.setSize(menuGraphical.buttonSize);
    menuGraphical.exitButton.setPosition(menuGraphical.exitPosition);
    ecs.addComponent(ecs.createEntity(), std::move(buttonExit));
    std::unique_ptr<MenuElement> menuWindow =
        std::make_unique<MenuWindow>(menu, menuGraphical.menuPosition, menuGraphical.menuSize, bgTexture);
    menuGraphical.menuBackground.setSize(menuGraphical.menuSize);
    menuGraphical.menuBackground.setPosition(menuGraphical.menuPosition);
    ecs.addComponent(ecs.createEntity(), std::move(menuWindow));
}

