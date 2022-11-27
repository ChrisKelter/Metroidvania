//
// Created by chris on 08.11.2022.
//

#include "InputSystem.h"
#include "../Util.h"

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

void InputSystem::update2(sf::RenderWindow &window, unsigned long playerId)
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
                moveLeft2(Move::start, playerId);
                break;
            case sf::Keyboard::D:
                moveRight2(Move::start, playerId);
                break ;
            case sf::Keyboard::W:
                jump2(playerId);
                break ;
            default:
                break;
            }
        }
        break;
        case sf::Event::KeyReleased:
            switch (event.key.code) {
            case sf::Keyboard::A:
                moveLeft2(Move::stop, playerId);
                break;
            case sf::Keyboard::D:
                moveRight2(Move::stop, playerId);
                break ;
            default:
                break;
            }
        default:
            break;
        }
    }
}

void InputSystem::moveLeft2(Move move, unsigned long playerId)
{
    auto &physics = getComponent<Physics>(playerId);
    //auto &velocity = getComponent<Velocity>(playerId);
    switch (move) {
    case Move::start:
        physics.force.x =-1 *  physics.movingForce.x;
        break ;
    case Move::stop:
        physics.force.x = 0;
        break ;
    }
}

void InputSystem::moveRight2(Move move, unsigned long playerId)
{
    auto &physics = getComponent<Physics>(playerId);
    //auto &velocity = getComponent<Velocity>(playerId);
    switch (move) {
    case Move::start:
        physics.force.x = physics.movingForce.x;
        break ;
    case Move::stop:
        physics.force.x = 0;
        break ;
    }
}

void InputSystem::jump2(unsigned long playerId)
{
    //auto &velocity = getComponent<Velocity>(playerId);
    auto &physics = getComponent<Physics>(playerId);
    //auto gravity = getComponent<Gravity>(playerId);
    auto &action = getComponent<Action>(playerId);
    auto collisionState = getComponent<CollisionState>(playerId);
    std::cout << "Collision state: " << collisionState.groundCollision << std::endl;

    if (collisionState.groundCollision) {
        physics.force.y = -1.0f * physics.movingForce.y;
        action = Action::jump;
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
        auto &action = getComponent<Action>(entity);

        if (action != Action::jump && Util::equals(gravity.y, 0, 1)) {
            velocity.y = -25; // has to be grater than gravity (=10)
            action = Action::jump;
        }
    }
}
