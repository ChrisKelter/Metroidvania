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
    ecs.addComponent(menu, CurrentState{CurrentState::mainMenu});
    ecs.addComponent(menu, MenuGraphical{}); 
    buildPauseMenu(menu);
    buildStats(menu, player);
    buildGameWon(menu);
    buildGameLost(menu);
    buildMain(menu);
    (void) player; 
    return menu;
}


void MenuBuilder::buildPauseMenu(ecs::EntityId menu)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/Window3.png");
    const auto buttonTexture = textureManager.loadTexture("graphics/menu/BTN_Empty.png");
    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);

    std::unique_ptr<MenuElement>  menuWindow =
        std::make_unique<MenuComponent>(menu, CurrentState::paused, menuGraphical.menuPosition, menuGraphical.menuSize, bgTexture);
    MenuComponent *menuWindowComponent = static_cast<MenuComponent*>(menuWindow.get());
    ecs.addComponent(ecs.createEntity(), std::move(menuWindow));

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
}

void MenuBuilder::buildMain(ecs::EntityId menu)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/WindowMain.png");
    const auto buttonTexture = textureManager.loadTexture("graphics/menu/BTN_Empty.png");
    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);


    std::unique_ptr<MenuElement> mainMenuWindow =
        std::make_unique<MenuComponent>(menu, CurrentState::mainMenu, menuGraphical.mainMenuPosition, menuGraphical.mainMenuSize, bgTexture);
    MenuComponent *mainMenuWindowComponent = static_cast<MenuComponent*>(mainMenuWindow.get()); // TODO ugly cast
    ecs.addComponent(ecs.createEntity(), std::move(mainMenuWindow));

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
        
        /*
        float pos_x = (spec.pos.x + btn.getGlobalBounds().width/3.0f) -
                  (text.getLocalBounds().width/2);
        float pos_y = (spec.pos.y + btn.getGlobalBounds().height/3.0f) -
                  (text.getLocalBounds().height/2);
        text.setPosition(pos_x, pos_y); 
        */
        //setTextPosition(btn, spec.pos, text); 
        mainMenuWindowComponent->addButtonText(text);
    }
}

void MenuBuilder::buildGameWon(ecs::EntityId menu)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/WindowMain.png");

    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);

    std::unique_ptr<MenuElement> backgroundWindowWon =
        std::make_unique<MenuComponent>(menu, CurrentState::gameWon, menuGraphical.mainMenuPosition, menuGraphical.mainMenuSize, bgTexture);
    MenuComponent *windowWonComponent = static_cast<MenuComponent*>(backgroundWindowWon.get());
    ecs.addComponent(ecs.createEntity(), std::move(backgroundWindowWon));

    sf::Text text;
    text.setFillColor(sf::Color::White); 
    text.setString("YOU WON!"); 
    text.setCharacterSize(144); 
    
    sf::Vector2f pos = menuGraphical.mainMenuPosition; 
    float xPos = (pos.x + menuGraphical.mainMenuSize.x / 3) - (text.getLocalBounds().width / 2)-100;
    float yPos = (pos.y + menuGraphical.mainMenuSize.y / 3) - (text.getLocalBounds().height / 2);
    text.setPosition(xPos, yPos);

    windowWonComponent->addButtonText(text); 
    
}

void MenuBuilder::buildGameLost(ecs::EntityId menu)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/WindowMain.png");

    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);

    std::unique_ptr<MenuElement> backgroundWindowLost =
        std::make_unique<MenuComponent>(menu, CurrentState::playerDead, menuGraphical.mainMenuPosition, menuGraphical.mainMenuSize, bgTexture);
    MenuComponent *windowLostComponent = static_cast<MenuComponent*>(backgroundWindowLost.get());
    ecs.addComponent(ecs.createEntity(), std::move(backgroundWindowLost));

    sf::Text text;
    text.setFillColor(sf::Color::White); 
    text.setString("YOU DIED!"); 
    text.setCharacterSize(144); 
    
    sf::Vector2f pos = menuGraphical.mainMenuPosition; 
    float xPos = (pos.x + menuGraphical.mainMenuSize.x / 3) - (text.getLocalBounds().width / 2)-100;
    float yPos = (pos.y + menuGraphical.mainMenuSize.y / 3) - (text.getLocalBounds().height / 2);
    text.setPosition(xPos, yPos);

    windowLostComponent->addButtonText(text);  
}


void MenuBuilder::buildStats(ecs::EntityId menu, ecs::EntityId player)
{
    const auto bgTexture = textureManager.loadTexture("graphics/menu/Stats.png");
    
    (void) player; 

    auto &menuGraphical = ecs.getComponent<MenuGraphical>(menu);

    std::unique_ptr<MenuElement> statsWindow =
        std::make_unique<MenuComponent>(menu, CurrentState::statsMenu, menuGraphical.menuPosition, menuGraphical.menuSize, bgTexture);
    MenuComponent *statsWindowComponent = static_cast<MenuComponent*>(statsWindow.get());
    ecs.addComponent(ecs.createEntity(), std::move(statsWindow));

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
}
