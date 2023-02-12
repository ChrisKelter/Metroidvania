//
// Created by Kristina Magnussen on 20.01.2023
//

#include "MenuComponent.h"

MenuComponent::MenuComponent(const ecs::EntityId menu, const CurrentState state, const sf::RectangleShape menuWindow)
    : menu(menu), state(state)
{
    menuComponent = menuWindow;
    if (!font.loadFromFile("resources/fonts/impact.ttf")) {
        std::cout << "Font could not be loaded" << std::endl;
    }
}

void MenuComponent::update(const ecs::ECS &ecs)
{
    currentState = ecs.getComponent<CurrentState>(menu);
}

void MenuComponent::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    if (currentState == state) {
        target.draw(menuComponent, states);
        for (auto button : buttons) {
            target.draw(button, states);
        }
        for (auto text : buttonText) {
            text.setFont(font);
            target.draw(text, states);
        }
    }
}

void MenuComponent::addButton(sf::RectangleShape btnShape)
{
    buttons.push_back(btnShape);
}

void MenuComponent::addButtonText(sf::Text text)
{
    buttonText.push_back(text);
}

StatsMenuComponent::StatsMenuComponent(const ecs::EntityId menu, const ecs::EntityId &player, CurrentState state,
                                       const sf::RectangleShape menuWindow)
    : menu(menu), player(player), state(state)
{
    menuComponent = menuWindow;
    if (!font.loadFromFile("../resources/fonts/impact.ttf")) {
        std::cout << "Font could not be loaded" << std::endl;
    }
}

void StatsMenuComponent::update(const ecs::ECS &ecs)
{
    currentState = ecs.getComponent<CurrentState>(menu);
    int playerHealth = static_cast<int>(ecs.getComponent<Health>(player).current);
    health = std::to_string(playerHealth);
    doubleJump = ecs.getComponent<DoubleJump>(menu).doubleJump;
}

void StatsMenuComponent::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    if (currentState == state) {
        target.draw(menuComponent, states);
        for (auto button : buttons) {
            target.draw(button, states);
        }
        for (auto text : buttonText) {
            if (text.getString() == "HEALTH") {
                text.setString(text.getString() + ":   " + health);
            } else if (text.getString() == "DOUBLE JUMP") {
                if (!doubleJump) {
                    text.setString(text.getString() + ":    " + "NO");
                } else {
                    text.setString(text.getString() + ":    " + "YES");
                }
            }

            text.setFont(font);
            target.draw(text, states);
        }
    }
}

void StatsMenuComponent::addButton(sf::RectangleShape btnShape)
{
    buttons.push_back(btnShape);
}

void StatsMenuComponent::addButtonText(sf::Text text)
{
    buttonText.push_back(text);
}

InventoryMenuComponent::InventoryMenuComponent(const ecs::EntityId menu, const ecs::EntityId &player,
                                               CurrentState state, const sf::RectangleShape menuWindow)
    : menu(menu), player(player), state(state)
{
    menuComponent = menuWindow;
    if (!font.loadFromFile("../resources/fonts/impact.ttf")) {
        std::cout << "Font could not be loaded" << std::endl;
    }
}

void InventoryMenuComponent::update(const ecs::ECS &ecs)
{
    currentState = ecs.getComponent<CurrentState>(menu);

    auto &inv = ecs.getComponent<Inventory>(player);
    itemNumber.clear(); 
    items.clear(); 

    for (auto &item : inv.items) {
        std::cout << "item found" << std::endl;
        std::string name = item->entityName;
        if (auto search = itemNumber.find(name); search != itemNumber.end()) {
            int num = itemNumber.at(name);
            itemNumber[name] = num + 1;
        } else {
            itemNumber.insert(std::pair{name, 1});
            items.push_back(name);
        }
        // TODO: add string to list of items here?
        std::cout << name << std::endl;
    }
}

void InventoryMenuComponent::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    if (currentState == state) {
        target.draw(menuComponent, states);

        auto &shapes = buttons.at("fixed");
        for (auto button : shapes) {
            target.draw(button, states);
        }

        for (auto name : items) {
            auto &shapes = buttons.at(name);
            auto &texts = buttonText.at(name);

                for (auto button : shapes)
            {
                target.draw(button, states);
            }

            for (auto text : texts) {
                text.setFont(font);
                if (!text.getString().isEmpty()) {
                    text.setString(std::to_string(itemNumber.at(name)) + "  :  " + text.getString());
                }
                
                target.draw(text, states);
            }
        }
    }
}

void InventoryMenuComponent::addButton(std::string name, sf::RectangleShape btnShape)
{
    if (auto search = buttons.find(name); search != buttons.end()) {
        auto &shapes = buttons.at(name);
        shapes.push_back(btnShape);

    } else {
        buttons.insert(std::pair{name, std::vector<sf::RectangleShape>{btnShape}});
    }
}

void InventoryMenuComponent::addButtonText(std::string name, sf::Text text)
{
    if (auto search = buttonText.find(name); search != buttonText.end()) {
        auto &texts = buttonText.at(name);
        texts.push_back(text);

    } else {
        buttonText.insert(std::pair{name, std::vector<sf::Text>{text}});
    }
}
