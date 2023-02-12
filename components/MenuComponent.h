//
// Created by Kristina Magnussen on 20.01.2023
//

#pragma once

#include "../components/MenuGraphical.h"
#include "../components/components.h"
#include "../components/Item.h"
#include "../ecs/ECS.h"
#include "../systems/MenuSystem.h"
#include <sstream>
#include <string>

class MenuComponent : public MenuElement {
  public:
    MenuComponent(ecs::EntityId menuEntity, const CurrentState state, const sf::RectangleShape menuComponent);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;
    void addButton(sf::RectangleShape button);
    void addButtonText(sf::Text text);

  private:
    std::vector<sf::RectangleShape> buttons;
    std::vector<sf::Text> buttonText;
    const ecs::EntityId menu;
    sf::RectangleShape menuComponent;
    const CurrentState state;
    CurrentState currentState;
    sf::Font font;
};

class StatsMenuComponent : public MenuElement {
  public:
    StatsMenuComponent(ecs::EntityId menuEntity, const ecs::EntityId& playerEntity, const CurrentState state,
                       const sf::RectangleShape menuComponent);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;
    void addButton(sf::RectangleShape button);
    void addButtonText(sf::Text text);

  private:
    std::vector<sf::RectangleShape> buttons;
    std::vector<sf::Text> buttonText;
    const ecs::EntityId menu;
    const ecs::EntityId& player;
    sf::RectangleShape menuComponent;
    const CurrentState state;
    CurrentState currentState;
    std::string health;
    bool doubleJump;
    sf::Font font;
};

class InventoryMenuComponent : public MenuElement {
  public:
    InventoryMenuComponent(ecs::EntityId menuEntity, const ecs::EntityId& playerEntity, const CurrentState state,
                       const sf::RectangleShape menuComponent);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;
    void addButton(std::string name, sf::RectangleShape button);
    void addButtonText(std::string name, sf::Text text);

  private:
    std::map<std::string, std::vector<sf::RectangleShape>> buttons{};
    std::map<std::string, std::vector<sf::Text>> buttonText{};
    std::vector<std::string> items; 
    std::map<std::string, int> itemNumber; 
    const ecs::EntityId menu;
    const ecs::EntityId& player;
    sf::RectangleShape menuComponent;
    const CurrentState state;
    CurrentState currentState;
    sf::Font font;
};
