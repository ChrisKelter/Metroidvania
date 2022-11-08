//
// Created by chris on 08.11.2022.
//

#include "InputSystem.h"

void InputSystem::update(sf::RenderWindow &window)
{
    sf::Event event{};
    while (window.pollEvent(event)) {
        switch (event.type) {
        case sf::Event::Closed: {
            window.close();
            break;
        }
        case sf::Event::Resized: {
            sf::FloatRect visibleArea(0, 0, (float)event.size.width, (float)event.size.height);
            window.setView(sf::View(visibleArea));
            bounceSystem->SetBounds(visibleArea);
            sf::Listener::setPosition(window.getView().getCenter().x, window.getView().getCenter().y, 0);
            break;
        }
        case sf::Event::KeyPressed: {
            switch (event.key.code) {
            case sf::Keyboard::A:
                moveLeft(Move::start);
                break;
            case sf::Keyboard::D:
                moveRight(Move::start);
                break ;
            case sf::Keyboard::W:
                jump();
                break ;
            default:
                break;
            }
        }
        break;
        case sf::Event::KeyReleased:
            switch (event.key.code) {
            case sf::Keyboard::A:
                moveLeft(Move::stop);
                break;
            case sf::Keyboard::D:
                moveRight(Move::stop);
                break ;
            default:
                break;
            }
        default:
            break;
        }
    }
}

void InputSystem::moveLeft(Move move)
{
    for (auto entity : entities) {
        auto &velocity = getComponent<Velocity>(entity);

        switch (move)
        {
        case Move::start:
            velocity.x = -10;
            break;
        case Move::stop:
            velocity.x = 0;
            break ;
        }
    }
}

void InputSystem::moveRight(Move move)
{
    for (auto entity : entities) {
        auto &velocity = getComponent<Velocity>(entity);
        //auto &actionState = getComponent<ActionState>(entity);

        switch (move)
        {
        case Move::start:
            velocity.x = 10;
            break;
        case Move::stop:
            velocity.x = 0;
            break ;
        }
    }
}

void InputSystem::jump()
{
    for (auto entity : entities) {
        auto &velocity = getComponent<Velocity>(entity);
        auto gravity = getComponent<Gravity>(entity);
        auto &actionState = getComponent<ActionState>(entity);

        if (actionState.action != Action::jump && Util::equals(gravity.y, 0, 1)) {
            velocity.y = -30; // has to be grater than gravity (=10)
            actionState.action = Action::jump;
        }
    }
}
