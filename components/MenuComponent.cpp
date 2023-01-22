//
// Created by Kristina Magnussen on 20.01.2023
//

#include "MenuComponent.h"


MenuComponent::MenuComponent(const ecs::EntityId menu, const CurrentState state, const sf::Vector2f &position, const sf::Vector2f &size,
                       const std::shared_ptr<sf::Texture> texture)
    : menu(menu), state (state)
{ 
    shape = sf::RectangleShape(size);
    shape.setFillColor(sf::Color::White);
    shape.setSize(size);
    shape.setPosition(position);
    shape.setTexture(texture.get());

    if (!font.loadFromFile("../resources/fonts/impact.ttf")) {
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
        target.draw(shape, states);
        for (auto button : buttons) {
            target.draw(button, states);
        } 
        for (auto text : buttonText) {
            text.setFont(font); 
            target.draw(text, states); 
        }
    }
}

void MenuComponent::addButton(sf::RectangleShape btnShape) {
    buttons.push_back(btnShape);
}

void MenuComponent::addButtonText(sf::Text text) { 
    buttonText.push_back(text);
}

/*
StatsMenuComponent::StatsMenuComponent(const ecs::EntityId menu, const ecs::EntityId player, const CurrentState state, const sf::Vector2f &position, const sf::Vector2f &size,
                       const std::shared_ptr<sf::Texture> texture)
    : menu(menu), state (state), player (player)
{ 
    shape = sf::RectangleShape(size);
    shape.setFillColor(sf::Color::White);
    shape.setSize(size);
    shape.setPosition(position);
    shape.setTexture(texture.get());

    if (!font.loadFromFile("../resources/fonts/impact.ttf")) {
        std::cout << "Font could not be loaded" << std::endl;
    }
}


void StatsMenuComponent::update(const ecs::ECS &ecs)
{
    currentState = ecs.getComponent<CurrentState>(menu);
    health = ecs.getComponent<Health>(player).current; 
}


void StatsMenuComponent::draw(sf::RenderTarget &target, sf::RenderStates states) const 
{
    sf::Text health; 
    if (currentState == state) {
        target.draw(shape, states);
        for (auto button : buttons) {
            target.draw(button, states);
        } 
        for (auto text : buttonText) {
            text.setFont(font); 
            target.draw(text, states); 
        }
    }
}

void StatsMenuComponent::addButton(sf::RectangleShape btnShape) {
    buttons.push_back(btnShape);
}

void StatsMenuComponent::addButtonText(sf::Text text) { 
    buttonText.push_back(text);
}

*/