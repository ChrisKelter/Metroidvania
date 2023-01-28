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

    std::vector<std::unique_ptr<MenuElement>> menuElements; 
    ecs.addComponent(menu, CurrentState{CurrentState::mainMenu});
    ecs.addComponent(menu, MenuGraphical{}); 
    
    auto pauseWindow = buildPauseMenu(menu);
    auto statsWindow = buildStats(menu, player);
    auto gameWon = buildGameWon(menu);
    auto gameLost = buildGameLost(menu);
    auto mainMenuWindow= buildMain(menu);
    menuElements.push_back(std::move(pauseWindow)); 
    menuElements.push_back(std::move(statsWindow)); 
    menuElements.push_back(std::move(gameWon)); 
    menuElements.push_back(std::move(gameLost)); 
    menuElements.push_back(std::move(mainMenuWindow)); 
    (void) player; 
    ecs.addComponent(menu, std::move(menuElements)); 
    return menu;
}


std::unique_ptr<MenuElement> MenuBuilder::buildPauseMenu(ecs::EntityId menu)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/Window3.png");
    const auto buttonTexture = textureManager.loadTexture("graphics/menu/BTN_Empty.png");

    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);

    menuGraphical.menuWindow.setTexture(bgTexture.get()); 
    std::unique_ptr<MenuElement>  menuWindow =
        std::make_unique<MenuComponent>(menu, CurrentState::paused, menuGraphical.menuWindow);
    MenuComponent *menuWindowComponent = static_cast<MenuComponent*>(menuWindow.get());

    for (auto spec : menuGraphical.buttonPause) {
        sf::Text text;
        spec.button.setTexture(buttonTexture.get());
        menuWindowComponent->addButton(spec.button);
        
        text.setFillColor(sf::Color::White); 
        text.setString(spec.name); 
        text.setCharacterSize(36); 

        sf::Vector2f pos = spec.button.getPosition(); 
        float xPos = (pos.x + spec.button.getGlobalBounds().width / 3) - (text.getLocalBounds().width / 2) - 30;
        float yPos = (pos.y + spec.button.getGlobalBounds().height / 3) - (text.getLocalBounds().height / 2) - 15;
        text.setPosition(xPos, yPos);
        menuWindowComponent->addButtonText(text);
    }
    return menuWindow; 
}

std::unique_ptr<MenuElement> MenuBuilder::buildMain(ecs::EntityId menu)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/WindowMain.png");
    const auto buttonTexture = textureManager.loadTexture("graphics/menu/BTN_Empty.png");

    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);

    menuGraphical.mainMenuWindow.setTexture(bgTexture.get()); 
    std::unique_ptr<MenuElement> mainMenuWindow =
        std::make_unique<MenuComponent>(menu, CurrentState::mainMenu, menuGraphical.mainMenuWindow);
    MenuComponent *mainMenuWindowComponent = static_cast<MenuComponent*>(mainMenuWindow.get()); // TODO ugly cast

    for (auto spec : menuGraphical.buttonMain) {
        sf::Text text;
        spec.button.setTexture(buttonTexture.get());
        mainMenuWindowComponent->addButton(spec.button);
        
        text.setFillColor(sf::Color::White); 
        text.setString(spec.name); 
        text.setCharacterSize(48); 
        

        sf::Vector2f pos = spec.button.getPosition(); 
        float xPos = (pos.x + spec.button.getGlobalBounds().width / 3) - (text.getLocalBounds().width / 2) - 40;
        float yPos = (pos.y + spec.button.getGlobalBounds().height / 3) - (text.getLocalBounds().height / 2) - 20;
        text.setPosition(xPos, yPos);
        
        mainMenuWindowComponent->addButtonText(text);
    }
    return mainMenuWindow; 
}

std::unique_ptr<MenuElement> MenuBuilder::buildGameWon(ecs::EntityId menu)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/WindowMain.png");

    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);

    menuGraphical.mainMenuWindow.setTexture(bgTexture.get()); 
    std::unique_ptr<MenuElement> backgroundWindowWon =
        std::make_unique<MenuComponent>(menu, CurrentState::gameWon, menuGraphical.mainMenuWindow);
    MenuComponent *windowWonComponent = static_cast<MenuComponent*>(backgroundWindowWon.get());

    sf::Text text;
    text.setFillColor(sf::Color::White); 
    text.setString("YOU WON!"); 
    text.setCharacterSize(144); 
    
    sf::Vector2f pos = {0,0}; 
    float xPos = (pos.x + menuGraphical.mainMenuSize.x / 3) - (text.getLocalBounds().width / 2)-100;
    float yPos = (pos.y + menuGraphical.mainMenuSize.y / 3) - (text.getLocalBounds().height / 2);
    text.setPosition(xPos, yPos);

    windowWonComponent->addButtonText(text); 

    return backgroundWindowWon; 
}

std::unique_ptr<MenuElement> MenuBuilder::buildGameLost(ecs::EntityId menu)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/WindowMain.png");

    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);

    menuGraphical.mainMenuWindow.setTexture(bgTexture.get()); 
    std::unique_ptr<MenuElement> backgroundWindowLost =
        std::make_unique<MenuComponent>(menu, CurrentState::playerDead, menuGraphical.mainMenuWindow);
    MenuComponent *windowLostComponent = static_cast<MenuComponent*>(backgroundWindowLost.get());

    sf::Text text;
    text.setFillColor(sf::Color::White); 
    text.setString("YOU DIED!"); 
    text.setCharacterSize(144); 
    
    sf::Vector2f pos = {0,0}; 
    float xPos = (pos.x + menuGraphical.mainMenuSize.x / 3) - (text.getLocalBounds().width / 2)-100;
    float yPos = (pos.y + menuGraphical.mainMenuSize.y / 3) - (text.getLocalBounds().height / 2);
    text.setPosition(xPos, yPos);

    windowLostComponent->addButtonText(text);  

    return backgroundWindowLost; 
}


std::unique_ptr<MenuElement> MenuBuilder::buildStats(ecs::EntityId menu, ecs::EntityId player)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/Stats.png");
    
    (void) player; 

    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);
    menuGraphical.statsWindow.setTexture(bgTexture.get()); 

    std::unique_ptr<MenuElement> statsWindow =
        std::make_unique<MenuComponent>(menu, CurrentState::statsMenu, menuGraphical.statsWindow);
    MenuComponent *statsWindowComponent = static_cast<MenuComponent*>(statsWindow.get());

    for (auto spec : menuGraphical.buttonStats) {
        sf::Text text;
        const auto texture = textureManager.loadTexture(spec.texture);
        spec.button.setTexture(texture.get());
        statsWindowComponent->addButton(spec.button);
        
        text.setFillColor(sf::Color::White); 
        text.setString(spec.name); 
        text.setCharacterSize(36); 

        sf::Vector2f pos = spec.button.getPosition(); 
        float xPos = (pos.x + spec.button.getGlobalBounds().width / 3) - (text.getLocalBounds().width / 2) - 10;
        float yPos = (pos.y + spec.button.getGlobalBounds().height / 3) - (text.getLocalBounds().height / 2) - 10;
        text.setPosition(xPos, yPos);
        statsWindowComponent->addButtonText(text);
    }
    return statsWindow; 
}
