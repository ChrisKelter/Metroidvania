//
// Created by chris on 08.11.2022.
//

#include "InputSystem.h"

void InputSystem::update(sf::RenderWindow &window, ecs::EntityId playerId, ecs::EntityId menu)
{
    sf::Event event{};
    while (window.pollEvent(event)) {
        switch (event.type) {
        case sf::Event::Closed: {
            window.close();
            break;
        }
        case sf::Event::Resized: {
            auto view = window.getView();
            view.setSize((float )event.size.width, (float )event.size.height);
            window.setView(view);
            // TODO: remove? sf::Listener::setPosition(window.getView().getCenter().x, window.getView().getCenter().y, 0);
            break;
        }
        case sf::Event::KeyPressed: {
            switch (event.key.code) {
            case sf::Keyboard::A:
                moveLeft(Move::start, playerId);
                break;
            case sf::Keyboard::D:
                moveRight(Move::start, playerId);
                break ;
            case sf::Keyboard::W:
                jump(playerId);
                break ;
            default:
                break;
            }
        }
        break;
        case sf::Event::KeyReleased:
            switch (event.key.code) {
            case sf::Keyboard::A:
                moveLeft(Move::stop, playerId);
                break;
            case sf::Keyboard::D:
                moveRight(Move::stop, playerId);
                break ;
            case sf::Keyboard::Escape:
                pauseGame(window, menu);
            default:
                break;
            }
        default:
            break;
        }
    }
}

void InputSystem::pauseGame(sf::RenderWindow &window, ecs::EntityId menu) {
    std::cout << "Game paused" << std::endl;

    auto &state = getComponent<CurrentState>(menu);
    state = state == CurrentState::paused ? CurrentState::playing : CurrentState::paused;;

    /*
    sf::RectangleShape menuScreen;
    menuScreen.setFillColor(sf::Color(255, 255, 255, 150));
	menuScreen.setSize({ 50.f, 50.f });
    menuScreen.setPosition(220, 330);
    window.draw(menuScreen);
    window.display();
    */

    // dummy command to use the window parameter
    window.getSize();
}

void InputSystem::moveLeft(Move move, ecs::EntityId playerId)
{
    auto &physics = getComponent<Physics>(playerId);
    auto &action = getComponent<Action>(playerId);
    switch (move) {
    case Move::start:
        physics.force.x =-1 *  physics.movingForce.x;
        if (action == Action::jump) {
            action = Action::jumpLeft;
        } else {
            action = Action::moveLeft;
        }
        break ;
    case Move::stop:
        physics.force.x = 0;
        if (action == Action::jumpLeft) {
            action = Action::jump;
        } else {
            action = Action::none;
        }
        break ;
    }
}

void InputSystem::moveRight(Move move, ecs::EntityId playerId)
{
    auto &physics = getComponent<Physics>(playerId);
    auto &action = getComponent<Action>(playerId);
    switch (move) {
    case Move::start:
        physics.force.x = physics.movingForce.x;
        if (action == Action::jump) {
            action = Action::jumpRight;
        } else {
            action = Action::moveRight;
        }
        break ;
    case Move::stop:
        physics.force.x = 0;
        if (action == Action::jumpRight) {
            action = Action::jump;
        } else {
            action = Action::none;
        }
        break ;
    }
}

void InputSystem::jump(ecs::EntityId playerId)
{
    auto &physics = getComponent<Physics>(playerId);
    auto &action = getComponent<Action>(playerId);
    //auto &velocity = getComponent<Velocity>(playerId);
    auto collisionState = getComponent<CollisionState>(playerId);

    if (!isJumping(action) && collisionState.groundCollision) {
        physics.force.y = -1.0f * physics.movingForce.y;
        physics.jumpCurrentForceDuration = sf::Time::Zero;
        action = Action::jump;
    }
}

bool InputSystem::isJumping(Action action)
{
    if (action == Action::jump)
        return true;
    if (action == Action::jumpLeft)
        return true;
    if (action == Action::jumpRight)
        return true;
    return false;
}
