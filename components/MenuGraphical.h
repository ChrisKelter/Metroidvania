//
// Created by Kristina Magnussen on 22.01.2023
//

#pragma once

#include "../ecs/ECS.h"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Shape.hpp>

class MenuGraphical {

    struct ButtonSpecification {
        std::string text;
        sf::RectangleShape button;
    };

    struct ButtonSpecialSpecification {
        std::string text;
        sf::RectangleShape button;
        std::string texture;
    };

    struct ButtonInventorySpecification {
        std:: string name; 
        std::string text;
        sf::RectangleShape button;
        std::string texture;
    };

    struct TextSpecification {
        std::string text;
        sf::Vector2f pos;
        sf::Vector2f size;
    };

  public:
    sf::View view = sf::View(sf::Vector2f(500, 300), sf::Vector2f(1000, 600));

    sf::Vector2f menuSize{350, 500};

    sf::Vector2f mainMenuSize{1000, 600};

    sf::Vector2f gameTitlePosition{300, 10};

    std::vector<ButtonSpecification> buttonMain;
    std::vector<ButtonSpecification> buttonPause;
    std::vector<ButtonSpecialSpecification> buttonStats;
    std::vector<ButtonInventorySpecification> buttonInventory;

    sf::Vector2f mainMenuButtonSize{350, 100};
    sf::Vector2f narrowButtonSize{250, 50};
    sf::Vector2f buttonSize{250, 70};
    sf::Vector2f smallButtonSize{70, 70};
    sf::Vector2f iconSize{50, 50};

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
    sf::RectangleShape jump = sf::RectangleShape(narrowButtonSize);
    sf::RectangleShape backButton = sf::RectangleShape(smallButtonSize);
    sf::RectangleShape mainButton = sf::RectangleShape(mainMenuButtonSize);

    sf::RectangleShape foodButton = sf::RectangleShape(narrowButtonSize);
    sf::RectangleShape pizzaIcon = sf::RectangleShape(iconSize);
    sf::RectangleShape shoesButton = sf::RectangleShape(narrowButtonSize);
    sf::RectangleShape shoesIcon = sf::RectangleShape(iconSize);
    sf::RectangleShape keyButton = sf::RectangleShape(narrowButtonSize);
    sf::RectangleShape keyIcon = sf::RectangleShape(iconSize);

    MenuGraphical()
    {
        menuWindow.setPosition({320, 40});
        statsWindow.setPosition({320, 40});
        mainMenuWindow.setPosition({0, 0});

        loadGameButton.setPosition({300, 150});
        newGameButton.setPosition({300, 290});
        exitButton.setPosition({300, 430});

        continueButton.setPosition({370, 140});
        goMainButton.setPosition({370, 240});
        inventoryButton.setPosition({370, 340});
        statsButton.setPosition({370, 440});

        health.setPosition({370, 110});
        jump.setPosition({370, 190});
        backButton.setPosition({340, 450});

        
        foodButton.setPosition({395,113});
        pizzaIcon.setPosition({340,110});
        keyButton.setPosition({395,193});
        keyIcon.setPosition({340, 190});
        shoesButton.setPosition({395,273});
        shoesIcon.setPosition({340,270});

        mainButton.setPosition({300, 430});

        buttonMain.push_back({"LOAD GAME", loadGameButton});
        buttonMain.push_back({"NEW GAME", newGameButton});
        buttonMain.push_back({"EXIT GAME", exitButton});

        buttonPause.push_back({"CONTINUE", continueButton});
        buttonPause.push_back({"MAIN MENU", goMainButton});
        buttonPause.push_back({"INVENTORY", inventoryButton});
        buttonPause.push_back({"STATS", statsButton});

        buttonStats.push_back({"HEALTH", health, "graphics/menu/Heart_BTN.png"});
        buttonStats.push_back({"DOUBLE JUMP", jump, "graphics/menu/Level_BTN.png"});
        buttonStats.push_back({" ", backButton, "graphics/menu/Backward_BTN.png"});

        buttonInventory.push_back({"fixed", " ", backButton, "graphics/menu/Backward_BTN.png"});
        buttonInventory.push_back({"heart", "USE FOR +20 HEALTH", foodButton, "graphics/menu/Empty_BTN_2.png"});
        buttonInventory.push_back({"heart", "", pizzaIcon, "graphics/menu/Pizza.png"});
        buttonInventory.push_back({"key", "", keyIcon, "graphics/menu/Key.png"});
        buttonInventory.push_back({"key", "UNLOCKS DOORS", keyButton, "graphics/menu/Empty_BTN.png"});
        buttonInventory.push_back({"shoes", "", shoesIcon, "graphics/menu/Shoes.png"});
        buttonInventory.push_back({"shoes", "IMPROVE YOUR JUMP", shoesButton, "graphics/menu/Empty_BTN.png"});
    }
};