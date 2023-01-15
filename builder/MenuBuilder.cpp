//
// Created by Kristina Magnussen on 08.12.2022
//

#include "MenuBuilder.h"

MenuBuilder::MenuBuilder(ecs::ECS &ecs, TextureManager &textureManager) : Builder(ecs), textureManager(textureManager)
{
}

ecs::EntityId MenuBuilder::build(ecs::EntityId player)
{
    ecs::EntityId menu = ecs.createEntity();
    ecs.addComponent(menu, CurrentState{CurrentState::statsMenu});
    ecs.addComponent(menu, MenuGraphical{});
    buildPauseMenu(menu);
    buildGameOver(menu);
    buildMain(menu);
    buildStats(menu, player);
    return menu;
}

void MenuBuilder::buildPauseMenu(ecs::EntityId menu)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/Window3.png");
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

    std::unique_ptr<MenuElement> gameTitle = std::make_unique<MainMenuButton>(
        menu, menuGraphical.gameTitlePosition, menuGraphical.gameTitleSize, gameTitleTexture);
    ecs.addComponent(ecs.createEntity(), std::move(gameTitle));

    std::unique_ptr<MenuElement> buttonExit = std::make_unique<MainMenuButton>(
        menu, menuGraphical.exitPosition, menuGraphical.mainMenuButtonSize, exitTexture);
    menuGraphical.exitButton.setSize(menuGraphical.mainMenuButtonSize);
    menuGraphical.exitButton.setPosition(menuGraphical.exitPosition);
    ecs.addComponent(ecs.createEntity(), std::move(buttonExit));

    std::unique_ptr<MenuElement> buttonLoadGame = std::make_unique<MainMenuButton>(
        menu, menuGraphical.loadGamePosition, menuGraphical.mainMenuButtonSize, loadGameTexture);
    menuGraphical.loadGameButton.setSize(menuGraphical.mainMenuButtonSize);
    menuGraphical.loadGameButton.setPosition(menuGraphical.loadGamePosition);
    ecs.addComponent(ecs.createEntity(), std::move(buttonLoadGame));

    std::unique_ptr<MenuElement> buttonNewGame = std::make_unique<MainMenuButton>(
        menu, menuGraphical.newGamePosition, menuGraphical.mainMenuButtonSize, newGameTexture);
    menuGraphical.newGameButton.setSize(menuGraphical.mainMenuButtonSize);
    menuGraphical.newGameButton.setPosition(menuGraphical.newGamePosition);
    ecs.addComponent(ecs.createEntity(), std::move(buttonNewGame));

    std::unique_ptr<MenuElement> mainMenuWindow =
        std::make_unique<MainMenuWindow>(menu, menuGraphical.mainMenuPosition, menuGraphical.mainMenuSize, bgTexture);
    ecs.addComponent(ecs.createEntity(), std::move(mainMenuWindow));
}

void MenuBuilder::buildGameOver(ecs::EntityId menu)
{
    const auto winTexture = textureManager.loadTexture("graphics/menu/You_Won.png");
    const auto deathTexture = textureManager.loadTexture("graphics/menu/You_Died.png");

    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);

    std::unique_ptr<MenuElement> gameOverText = std::make_unique<GameOverElement>(
        menu, menuGraphical.gameOverTextPosition, menuGraphical.gameTitleSize, winTexture, deathTexture);
    ecs.addComponent(ecs.createEntity(), std::move(gameOverText));
}


void MenuBuilder::buildStats(ecs::EntityId menu, ecs::EntityId player)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/Stats.png");
    const auto backTexture = textureManager.loadTexture("graphics/menu/Backward_BTN.png");
    // TODO: use textureManager to load font?
    sf::Font font;
    if (!font.loadFromFile("../resources/fonts/impact.ttf")) {
        std::cout << "Font could not be loaded" << std::endl;
    }
    (void) player; 

    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);

    std::unique_ptr<MenuElement> backButton = std::make_unique<StatsButton>(menu, menuGraphical.backButtonPosition,
                                                                            menuGraphical.smallButtonSize, backTexture);
    menuGraphical.backButton.setSize(menuGraphical.smallButtonSize);
    menuGraphical.backButton.setPosition(menuGraphical.backButtonPosition);
    ecs.addComponent(ecs.createEntity(), std::move(backButton));

    std::unique_ptr<MenuElement> statsWindow =
        std::make_unique<StatsWindow>(menu, menuGraphical.menuPosition, menuGraphical.menuSize, bgTexture);
    ecs.addComponent(ecs.createEntity(), std::move(statsWindow));
}
