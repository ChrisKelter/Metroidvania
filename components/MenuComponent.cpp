//
// Created by Kristina Magnussen on 20.01.2023
//

#include "MenuComponent.h"


MenuComponent::MenuComponent(const ecs::EntityId menu, const CurrentState state, const sf::Vector2f &position, const sf::Vector2f &size,
                       const std::shared_ptr<sf::Texture> texture)
    : menu(menu), state (state)
{
    std::cout << state << std::endl; 
    shape = sf::RectangleShape(size);
    shape.setFillColor(sf::Color::White);
    shape.setSize(size);
    shape.setPosition(position);
    shape.setTexture(texture.get());
}


void MenuComponent::update(const ecs::ECS &ecs)
{
    auto &currentState = ecs.getComponent<CurrentState>(menu);
    if (currentState == state) {
        shape.setFillColor(sf::Color::White);
    } else {
        shape.setFillColor(sf::Color::Transparent);
    }
}


void MenuComponent::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    target.draw(shape, states);
}
