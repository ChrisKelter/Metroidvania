//
// Created by Kristina Magnussen on 22.01.2023
//

#pragma once

#include "../ecs/ECS.h"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Shape.hpp>

class MenuGraphical {

    struct ButtonSpecification {
        std::string name;
        sf::RectangleShape button;
    };

    struct ButtonSpecialSpecification {
        std::string name;
        sf::RectangleShape button;
        std::string texture; 
    };

    struct TextSpecification {
        std::string text;
        sf::Vector2f pos;
        sf::Vector2f size;
    };

  public:
    sf::View view = sf::View(sf::Vector2f(500, 300), sf::Vector2f(1000, 600)); // TODO fix hardcoded view

    sf::Vector2f menuSize{350, 500};

    sf::Vector2f mainMenuSize{1000, 600};

    sf::Vector2f gameTitlePosition{300, 10};

    std::vector<ButtonSpecification> buttonMain;
    std::vector<ButtonSpecification> buttonPause;
    std::vector<ButtonSpecialSpecification> buttonStats;
    std::vector<ButtonSpecialSpecification> buttonInventory;

    sf::Vector2f mainMenuButtonSize{350, 100};
    sf::Vector2f narrowButtonSize{250, 50};
    sf::Vector2f buttonSize{250, 70};
    sf::Vector2f smallButtonSize{70, 70};

    sf::RectangleShape mainMenuWindow = sf::RectangleShape(mainMenuSize);
    sf::RectangleShape menuWindow = sf::RectangleShape(menuSize);
    sf::RectangleShape statsWindow = sf::RectangleShape(menuSize);

    sf::RectangleShape exitButton = sf::RectangleShape(mainMenuButtonSize);
    sf::RectangleShape loadGameButton = sf::RectangleShape(mainMenuButtonSize);
    sf::RectangleShape newGameButton = sf::RectangleShape(mainMenuButtonSize);

    sf::RectangleShape continueButton = sf::RectangleShape(buttonSize);
    sf::RectangleShape goMainButton = sf::RectangleShape(buttonSize);
    sf::RectangleShape inventoryButton = sf::RectangleShape(buttonSize);
    sf::RectangleShape statsButton = sf::RectangleShape(buttonSize);

    sf::RectangleShape health = sf::RectangleShape(narrowButtonSize);
    sf::RectangleShape level = sf::RectangleShape(narrowButtonSize);
    sf::RectangleShape backButton = sf::RectangleShape(smallButtonSize);

    sf::RectangleShape mainButton = sf::RectangleShape(mainMenuButtonSize);

    MenuGraphical()
    {
        menuWindow.setPosition({320, 40});
        statsWindow.setPosition({320,40}); 
        mainMenuWindow.setPosition({0,0});

        loadGameButton.setPosition({300, 150});
        newGameButton.setPosition({300, 290});
        exitButton.setPosition({300, 430});

        continueButton.setPosition({370, 140});
        goMainButton.setPosition({370, 240});
        inventoryButton.setPosition({370, 340});
        statsButton.setPosition({370, 440});

        health.setPosition({370, 110});
        level.setPosition({370, 190});
        backButton.setPosition({340, 450});

        mainButton.setPosition({300, 430});  

        buttonMain.push_back({"LOAD GAME", loadGameButton});
        buttonMain.push_back({"NEW GAME", newGameButton});
        buttonMain.push_back({"EXIT GAME", exitButton});

        buttonPause.push_back({"CONTINUE", continueButton});
        buttonPause.push_back({"MAIN MENU", goMainButton});
        buttonPause.push_back({"INVENTORY", inventoryButton});
        buttonPause.push_back({"STATS", statsButton});

        buttonStats.push_back({"HEALTH", health, "graphics/menu/Heart_BTN.png"});
        buttonStats.push_back({"LEVEL", level, "graphics/menu/Level_BTN.png"});
        buttonStats.push_back({" ", backButton, "graphics/menu/Backward_BTN.png"});

        buttonInventory.push_back({" ", backButton, "graphics/menu/Backward_BTN.png"});
    }
};