//
// Created by Kristina Magnussen on 20.01.2023
//

#include "MenuComponent.h"


MenuComponent::MenuComponent(const ecs::EntityId menu, const CurrentState state, const sf::RectangleShape menuWindow)
    : menu(menu), state (state)
{ 
    menuComponent = menuWindow; 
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

void MenuComponent::addButton(sf::RectangleShape btnShape) {
    buttons.push_back(btnShape);
}

void MenuComponent::addButtonText(sf::Text text) { 
    buttonText.push_back(text);
}

