//
// Created by chris on 08.11.2022.
//

#include "InputSystem.h"

void InputSystem::update(sf::RenderWindow &window, ecs::EntityId playerId, ecs::EntityId menu)
{
    static sf::Vector2i posMouse = {0, 0};
    sf::Vector2f mouseCoord = {0, 0};
    sf::Event event{};
    while (window.pollEvent(event)) {
        switch (event.type) {
        case sf::Event::Closed: {
            window.close();
            break;
        }

        case sf::Event::Resized: {
            auto view = window.getView();
            view.setSize((float)event.size.width, (float)event.size.height);
            window.setView(view);
            // TODO: remove? sf::Listener::setPosition(window.getView().getCenter().x, window.getView().getCenter().y,
            // 0);
            break;
        }
        case sf::Event::KeyPressed: {
            switch (event.key.code) {
            case sf::Keyboard::A:
                moveLeft(Move::start, playerId);
                break;
            case sf::Keyboard::D:
                moveRight(Move::start, playerId);
                break;
            case sf::Keyboard::W:
                jump(playerId);
                break;
            default:
                break;
            }
        } break;
        case sf::Event::KeyReleased: {
            switch (event.key.code) {
            case sf::Keyboard::A:
                moveLeft(Move::stop, playerId);
                break;
            case sf::Keyboard::D:
                moveRight(Move::stop, playerId);
                break;
            case sf::Keyboard::Escape:
                pauseGame(menu);
            default:
                break;
            }
        } break;
        case sf::Event::MouseButtonPressed:
            switch (event.mouseButton.button) {
            case (sf::Mouse::Left):
                posMouse = sf::Mouse::getPosition(window);
                //std::cout << posMouse.x << " " << posMouse.y << std::endl;
                mouseCoord = window.mapPixelToCoords(posMouse);
                clickButton(menu, mouseCoord, window);
                break;
            default:
                break;
            }
        default:
            break;
        }
    }
}

void InputSystem::pauseGame(ecs::EntityId menu)
{
    std::cout << "Game paused" << std::endl;

    auto &state = getComponent<CurrentState>(menu);
    state = state == CurrentState::paused ? CurrentState::playing : CurrentState::paused;
    ;
}

void InputSystem::clickButton(ecs::EntityId menu, sf::Vector2f mouseCoord, sf::RenderWindow &window)
{
    // std::cout << "Button clicked" << std::endl;
    auto &state = getComponent<CurrentState>(menu);
    //(void)mouseCoord;
    auto &menuGraphical = getComponent<MenuGraphical>(menu);
    if (state == CurrentState::paused) {
        // std::cout << "Paused" << std::endl;

        //auto r = menuGraphical.exitButton.getGlobalBounds();
        //std::cout << mouseCoord.x << " " << mouseCoord.y << std::endl;
        //std::cout << r.left << " " << r.top << " " << r.width << " " << r.height << std::endl;

        if (menuGraphical.exitButton.getGlobalBounds().contains(mouseCoord)) {
            std::cout << "Exit button clicked" << std::endl;
            window.close(); 
            
        } else if (menuGraphical.pauseButton.getGlobalBounds().contains(mouseCoord)) {
            std::cout << "Pause button clicked" << std::endl;
            state = CurrentState::playing; 
        } else {
            std::cout << "Clicked outside of menu" << std::endl;
        }
    }
}

void InputSystem::moveLeft(Move move, ecs::EntityId playerId)
{
    auto &physics = getComponent<Physics>(playerId);
    auto &action = getComponent<Action>(playerId);
    switch (move) {
    case Move::start:
        physics.force.x = -1 * physics.movingForce.x;
        if (action == Action::jump) {
            action = Action::jumpLeft;
        } else {
            action = Action::moveLeft;
        }
        break;
    case Move::stop:
        physics.force.x = 0;
        if (action == Action::jumpLeft) {
            action = Action::jump;
        } else {
            action = Action::none;
        }
        break;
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
        break;
    case Move::stop:
        physics.force.x = 0;
        if (action == Action::jumpRight) {
            action = Action::jump;
        } else {
            action = Action::none;
        }
        break;
    }
}

void InputSystem::jump(ecs::EntityId playerId)
{
    auto &physics = getComponent<Physics>(playerId);
    auto &action = getComponent<Action>(playerId);
    // auto &velocity = getComponent<Velocity>(playerId);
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
