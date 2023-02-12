//
// Created by Kristina Magnussen on 08.12.2022
//

#include "MenuBuilder.h"

MenuBuilder::MenuBuilder(ecs::ECS &ecs, TextureManager &textureManager) : Builder(ecs), textureManager(textureManager)
{
}

ecs::EntityId MenuBuilder::build(const ecs::EntityId& player)
{
    ecs::EntityId menu = ecs.createEntity();

    std::vector<std::unique_ptr<MenuElement>> menuElements;
    ecs.addComponent(menu, CurrentState{CurrentState::mainMenu});
    ecs.addComponent(menu, MenuGraphical{});
    ecs.addComponent(menu, Inventory{});
    ecs.addComponent(menu, DoubleJump{false});

    auto pauseWindow = buildPauseMenu(menu);
    auto statsWindow = buildStats(menu, player);
    auto inventoryWindow = buildInventory(menu, player);
    auto gameWon = buildGameWon(menu);
    auto gameLost = buildGameLost(menu);
    auto mainMenuWindow = buildMain(menu);


    menuElements.push_back(std::move(pauseWindow));
    menuElements.push_back(std::move(statsWindow));
    menuElements.push_back(std::move(gameWon));
    menuElements.push_back(std::move(gameLost));
    menuElements.push_back(std::move(mainMenuWindow));
    menuElements.push_back(std::move(inventoryWindow));
    ecs.addComponent(menu, std::move(menuElements));
    return menu;
}

sf::Text MenuBuilder::createText(sf::String textContent, int textSize, sf::RectangleShape shape, int yOffset,
                                 int xOffset)
{
    sf::Text text;
    text.setFillColor(sf::Color::White);
    text.setString(textContent);
    text.setCharacterSize(textSize);

    sf::FloatRect textRect = text.getLocalBounds();

    text.setOrigin(textRect.left + textRect.width / 2, textRect.top + textRect.height / 2);

    sf::Vector2f pos = shape.getPosition();
    float xPos = (pos.x + shape.getGlobalBounds().width / 3) - xOffset;
    float yPos = (pos.y + shape.getGlobalBounds().height / 2) - yOffset;
    text.setPosition(xPos, yPos);

    return text;
}

sf::Text MenuBuilder::createText(sf::String textContent, int textSize, sf::Vector2f size, sf::Vector2f pos, int yOffset,
                                 int xOffset)
{
    sf::Text text;
    text.setFillColor(sf::Color::White);
    text.setString(textContent);
    text.setCharacterSize(textSize);

    float xPos = (pos.x + size.x / 3) - (text.getGlobalBounds().width / 2) - xOffset;
    float yPos = (pos.y + size.y / 3) - (text.getGlobalBounds().height / 2) - yOffset;
    text.setPosition(xPos, yPos);

    return text;
}

std::unique_ptr<MenuElement> MenuBuilder::buildPauseMenu(ecs::EntityId menu)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/Window3.png");
    const auto buttonTexture = textureManager.loadTexture("graphics/menu/BTN_Empty.png");

    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);
    menuGraphical.menuWindow.setTexture(bgTexture.get());

    sf::Text text;
    int textSize = 36;

    MenuComponent menuComponent(menu, CurrentState::paused, menuGraphical.menuWindow);

    for (auto spec : menuGraphical.buttonPause) {

        spec.button.setTexture(buttonTexture.get());
        menuComponent.addButton(spec.button);

        text = createText(spec.text, textSize, spec.button, 25, 25);
        menuComponent.addButtonText(text);
    }
    return std::make_unique<MenuComponent>(menuComponent);
}

std::unique_ptr<MenuElement> MenuBuilder::buildMain(ecs::EntityId menu)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/WindowMain.png");
    const auto buttonTexture = textureManager.loadTexture("graphics/menu/BTN_Empty.png");

    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);
    menuGraphical.mainMenuWindow.setTexture(bgTexture.get());

    sf::Text text;
    int textSize = 48;

    MenuComponent menuComponent(menu, CurrentState::mainMenu, menuGraphical.mainMenuWindow);

    for (auto spec : menuGraphical.buttonMain) {

        spec.button.setTexture(buttonTexture.get());
        menuComponent.addButton(spec.button);

        text = createText(spec.text, textSize, spec.button, 40, 30);
        menuComponent.addButtonText(text);
    }
    return std::make_unique<MenuComponent>(menuComponent);
}

std::unique_ptr<MenuElement> MenuBuilder::buildGameWon(ecs::EntityId menu)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/WindowMain.png");
    const auto buttonTexture = textureManager.loadTexture("graphics/menu/BTN_Empty.png");
    sf::Text text;

    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);
    menuGraphical.mainMenuWindow.setTexture(bgTexture.get());

    MenuComponent menuComponent(menu, CurrentState::gameWon, menuGraphical.mainMenuWindow);

    text = createText("YOU WON!", 144, menuGraphical.mainMenuSize, {0, 0}, 0, 100);
    menuComponent.addButtonText(text);

    auto button = menuGraphical.mainButton;
    button.setTexture(buttonTexture.get());
    menuComponent.addButton(button);

    text = createText("MAIN MENU", 48, button, 40, 30);
    menuComponent.addButtonText(text);

    return std::make_unique<MenuComponent>(menuComponent);
}

std::unique_ptr<MenuElement> MenuBuilder::buildGameLost(ecs::EntityId menu)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/WindowMain.png");
    const auto buttonTexture = textureManager.loadTexture("graphics/menu/BTN_Empty.png");

    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);
    menuGraphical.mainMenuWindow.setTexture(bgTexture.get());

    sf::Text text;

    MenuComponent menuComponent(menu, CurrentState::playerDead, menuGraphical.mainMenuWindow);

    text = createText("YOU DIED!", 144, menuGraphical.mainMenuSize, {0, 0}, 0, 100);
    menuComponent.addButtonText(text);

    auto button = menuGraphical.mainButton;
    button.setTexture(buttonTexture.get());
    menuComponent.addButton(button);

    text = createText("MAIN MENU", 48, button, 40, 30);
    menuComponent.addButtonText(text);

    return std::make_unique<MenuComponent>(menuComponent);
}

std::unique_ptr<MenuElement> MenuBuilder::buildStats(ecs::EntityId menu, const ecs::EntityId &player)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/Stats.png");

    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);
    menuGraphical.statsWindow.setTexture(bgTexture.get());

    sf::Text text;
    int textSize = 22;

    StatsMenuComponent menuComponent(menu, player, CurrentState::statsMenu, menuGraphical.statsWindow);

    for (auto spec : menuGraphical.buttonStats) {

        const auto texture = textureManager.loadTexture(spec.texture);
        spec.button.setTexture(texture.get());
        menuComponent.addButton(spec.button);

        text = createText(spec.text, textSize, spec.button, 13, 20);
        menuComponent.addButtonText(text);
    }
    return std::make_unique<StatsMenuComponent>(menuComponent);
}

std::unique_ptr<MenuElement> MenuBuilder::buildInventory(ecs::EntityId menu, const ecs::EntityId &player)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/Stats.png");

    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);
    menuGraphical.statsWindow.setTexture(bgTexture.get());

    sf::Text text;
    int textSize = 22;

    InventoryMenuComponent menuComponent(menu, player, CurrentState::inventoryMenu, menuGraphical.statsWindow);

    for (auto spec : menuGraphical.buttonInventory) {

        const auto texture = textureManager.loadTexture(spec.texture);
        spec.button.setTexture(texture.get());
        menuComponent.addButton(spec.name, spec.button);

        text = createText(spec.text, textSize, spec.button, 13, 35);
        menuComponent.addButtonText(spec.name, text);
    }
    return std::make_unique<InventoryMenuComponent>(menuComponent);
}
