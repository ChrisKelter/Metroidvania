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
    ecs.addComponent(menu, CurrentState{CurrentState::mainMenu});
    ecs.addComponent(menu, MenuGraphical{});
    buildView(menu);
    buildMain(menu); 
    return menu;
}

void MenuBuilder::buildView(ecs::EntityId menu)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/Window.png");
    const auto continueTexture = textureManager.loadTexture("graphics/menu/Continue_BTN.png");
    const auto goMainTexture = textureManager.loadTexture("graphics/menu/Main_Menu_BTN.png");
    const auto inventoryTexture = textureManager.loadTexture("graphics/menu/Inventory_BTN.png");
    const auto statsTexture = textureManager.loadTexture("graphics/menu/Stats_BTN.png");
    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);

    std::unique_ptr<MenuElement> buttonContinue =
        std::make_unique<MenuButton>(menu, menuGraphical.continuePosition, menuGraphical.buttonSize, continueTexture);
    menuGraphical.continueButton.setSize(menuGraphical.buttonSize);
    menuGraphical.continueButton.setPosition(menuGraphical.continuePosition);
    ecs.addComponent(ecs.createEntity(), std::move(buttonContinue));

    std::unique_ptr<MenuElement> buttonGoMain =
        std::make_unique<MenuButton>(menu, menuGraphical.goMainPosition, menuGraphical.buttonSize, goMainTexture);
    menuGraphical.goMainButton.setSize(menuGraphical.buttonSize);
    menuGraphical.goMainButton.setPosition(menuGraphical.goMainPosition);
    ecs.addComponent(ecs.createEntity(), std::move(buttonGoMain));

    std::unique_ptr<MenuElement> buttonInventory =
        std::make_unique<MenuButton>(menu, menuGraphical.inventoryPosition, menuGraphical.buttonSize, inventoryTexture);
    menuGraphical.inventoryButton.setSize(menuGraphical.buttonSize);
    menuGraphical.inventoryButton.setPosition(menuGraphical.inventoryPosition);
    ecs.addComponent(ecs.createEntity(), std::move(buttonInventory));

     std::unique_ptr<MenuElement> buttonStats =
        std::make_unique<MenuButton>(menu, menuGraphical.statsPosition, menuGraphical.buttonSize, statsTexture);
    menuGraphical.statsButton.setSize(menuGraphical.buttonSize);
    menuGraphical.statsButton.setPosition(menuGraphical.statsPosition);
    ecs.addComponent(ecs.createEntity(), std::move(buttonStats));
 
    std::unique_ptr<MenuElement> menuWindow =
        std::make_unique<MenuWindow>(menu, menuGraphical.menuPosition, menuGraphical.menuSize, bgTexture);
    menuGraphical.menuBackground.setSize(menuGraphical.menuSize);
    menuGraphical.menuBackground.setPosition(menuGraphical.menuPosition);
    ecs.addComponent(ecs.createEntity(), std::move(menuWindow));
}

void MenuBuilder::buildMain(ecs::EntityId menu)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/WindowMain.png");
    const auto exitTexture = textureManager.loadTexture("graphics/menu/Exit_BTN.png");
    const auto loadGameTexture = textureManager.loadTexture("graphics/menu/Load_Game_BTN.png");
    const auto newGameTexture = textureManager.loadTexture("graphics/menu/New_Game_BTN.png");
    const auto gameTitleTexture = textureManager.loadTexture("graphics/menu/Title.png");

    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);

    std::unique_ptr<MenuElement> gameTitle =
        std::make_unique<MainMenuButton>(menu, menuGraphical.gameTitlePosition, menuGraphical.gameTitleSize, gameTitleTexture);
    ecs.addComponent(ecs.createEntity(), std::move(gameTitle));

    std::unique_ptr<MenuElement> buttonExit =
        std::make_unique<MainMenuButton>(menu, menuGraphical.exitPosition, menuGraphical.mainMenuButtonSize, exitTexture);
    menuGraphical.exitButton.setSize(menuGraphical.mainMenuButtonSize);
    menuGraphical.exitButton.setPosition(menuGraphical.exitPosition);
    ecs.addComponent(ecs.createEntity(), std::move(buttonExit));

    std::unique_ptr<MenuElement> buttonLoadGame =
        std::make_unique<MainMenuButton>(menu, menuGraphical.loadGamePosition, menuGraphical.mainMenuButtonSize, loadGameTexture);
    menuGraphical.loadGameButton.setSize(menuGraphical.mainMenuButtonSize);
    menuGraphical.loadGameButton.setPosition(menuGraphical.loadGamePosition);
    ecs.addComponent(ecs.createEntity(), std::move(buttonLoadGame));

    std::unique_ptr<MenuElement> buttonNewGame =
        std::make_unique<MainMenuButton>(menu, menuGraphical.newGamePosition, menuGraphical.mainMenuButtonSize, newGameTexture);
    menuGraphical.newGameButton.setSize(menuGraphical.mainMenuButtonSize);
    menuGraphical.newGameButton.setPosition(menuGraphical.newGamePosition);
    ecs.addComponent(ecs.createEntity(), std::move(buttonNewGame));

    std::unique_ptr<MenuElement> mainMenuWindow =
        std::make_unique<MainMenuWindow>(menu, menuGraphical.mainMenuPosition, menuGraphical.mainMenuSize, bgTexture);
    menuGraphical.menuBackground.setSize(menuGraphical.mainMenuSize);
    menuGraphical.menuBackground.setPosition(menuGraphical.mainMenuPosition);
    ecs.addComponent(ecs.createEntity(), std::move(mainMenuWindow));
}

