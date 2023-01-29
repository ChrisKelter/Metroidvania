//
// Created by chris on 08.11.2022.
//

#include "InputSystem.h"

void InputSystem::update(sf::RenderWindow &window, ecs::EntityId playerId, ecs::EntityId menu, bool &debug,
                         ecs::ECS &ecs)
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
            case sf::Keyboard::Up:
                startAttack(playerId);
                break;
            case sf::Keyboard::K:
                // TODO: remove when integrated with menu
                saveGame(ecs);
                break;
            case sf::Keyboard::L:
                // TODO: remove when integrated with menu
                loadGame(ecs);
                break;
            case sf::Keyboard::I:
                startInteraction(playerId);
                break ;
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
            case sf::Keyboard::Tab:
                debug = !debug;
                break;
            case sf::Keyboard::Escape:
                pauseGame(menu);
                break ;
            case sf::Keyboard::Up:
                stopAttack(playerId);
                break ;
            case sf::Keyboard::I:
                stopInteraction(playerId);
                break ;
            default:
                break;
            }
        } break;
        case sf::Event::MouseButtonPressed: {
            switch (event.mouseButton.button) {
            case (sf::Mouse::Left):
                posMouse = sf::Mouse::getPosition(window);
                mouseCoord = window.mapPixelToCoords(posMouse, getComponent<MenuGraphical>(menu).view);
                clickButton(menu, mouseCoord, window);
            default:
                break;
            }
        } break;
        default:
            break;
        }
    }
}

void InputSystem::pauseGame(ecs::EntityId menu)
{
    std::cout << "Game paused" << std::endl;

    auto &state = getComponent<CurrentState>(menu);

    switch (state) {
    case (CurrentState::playing):
        state = CurrentState::paused;
        break;
    case (CurrentState::gameWon):
        state = CurrentState::playing;
        break;
    case (CurrentState::playerDead):
        state = CurrentState::playing;
        break;
    default:
        break;
    }
}

void InputSystem::clickButton(ecs::EntityId menu, sf::Vector2f mouseCoord, sf::RenderWindow &window)
{
    auto &state = getComponent<CurrentState>(menu);
    auto &menuGraphical = getComponent<MenuGraphical>(menu);

    switch (state) {
    case (CurrentState::paused):
        if (menuGraphical.continueButton.getGlobalBounds().contains(mouseCoord)) {
            std::cout << "Continue button clicked" << std::endl;
            state = CurrentState::playing;

        } else if (menuGraphical.goMainButton.getGlobalBounds().contains(mouseCoord)) {
            std::cout << "Main menu button clicked" << std::endl;
            state = CurrentState::mainMenu;

        } else if (menuGraphical.inventoryButton.getGlobalBounds().contains(mouseCoord)) {
            std::cout << "Inventory button clicked" << std::endl;
            // TODO: implement inventory

        } else if (menuGraphical.statsButton.getGlobalBounds().contains(mouseCoord)) {
            std::cout << "Stats button clicked" << std::endl;
            state = CurrentState::statsMenu;

        } else {
            std::cout << "Clicked outside of menu" << std::endl;
        }
        break;
    case (CurrentState::mainMenu):
        if (menuGraphical.exitButton.getGlobalBounds().contains(mouseCoord)) {
            std::cout << "Exit button clicked" << std::endl;
            window.close();
        } else if (menuGraphical.newGameButton.getGlobalBounds().contains(mouseCoord)) {
            state = CurrentState::playing;
            // TODO: Here, the actual loading of new game still needs to happen
        } else if (menuGraphical.loadGameButton.getGlobalBounds().contains(mouseCoord)) {
            state = CurrentState::playing;
            // TODO: Here, the actual loading still needs to happen
        }
        break;
    case (CurrentState::statsMenu):
        if (menuGraphical.backButton.getGlobalBounds().contains(mouseCoord)) {
            std::cout << "Back button clicked" << std::endl;
            state = CurrentState::paused;
        }
        break;
    default:
        break;
    }
}


void InputSystem::moveLeft(Move move, ecs::EntityId playerId)
{
    auto &physics = getComponent<Physics>(playerId);
    auto &actionState = getComponent<ActionState>(playerId);
    switch (move) {
    case Move::start:
        physics.force.x = -1 * physics.movingForce.x;
        actionState.addAction(Action::moveLeft);
        break;
    case Move::stop:
        physics.force.x = 0;
        actionState.removeAction(Action::moveLeft);
        break;
    }
}

void InputSystem::moveRight(Move move, ecs::EntityId playerId)
{
    auto &physics = getComponent<Physics>(playerId);
    auto &actionState = getComponent<ActionState>(playerId);
    switch (move) {
    case Move::start:
        physics.force.x = physics.movingForce.x;
        actionState.addAction(Action::moveRight);
        break;
    case Move::stop:
        physics.force.x = 0;
        actionState.removeAction(Action::moveRight);
        break;
    }
}

void InputSystem::jump(ecs::EntityId playerId)
{
    auto &physics = getComponent<Physics>(playerId);
    auto &actionState = getComponent<ActionState>(playerId);
    auto collisionState = getComponent<CollisionState>(playerId);

    if (!actionState.isInAction(Action::jump) && !actionState.isInAction(Action::doubleJump) && collisionState.groundCollision) {
        physics.force.y = -1.0f * physics.movingForce.y;
        physics.jumpCurrentForceDuration = sf::Time::Zero;
        physics.currentDoubleJumpTimer = physics.doubleJumpDuration;
        actionState.addAction(Action::jump);
    }

    //else if (actionState.isInAction(Action::jump) && !actionState.isInAction(Action::doubleJump) && physics.jumpCount > 1)
    else if (actionState.isInAction(Action::jump) && !actionState.isInAction(Action::doubleJump) && physics.currentDoubleJumpTimer > sf::Time::Zero) {
        physics.force.y = -1.0f * physics.movingForce.y;
        physics.jumpCurrentForceDuration = sf::Time::Zero;
        actionState.addAction(Action::doubleJump);
    }
}

void InputSystem::startAttack(ecs::EntityId playerId)
{
    auto &actionState = getComponent<ActionState>(playerId);
    actionState.addAction(Action::attack);
}

void InputSystem::stopAttack(ecs::EntityId playerId) {
    auto &actionState = getComponent<ActionState>(playerId);
    actionState.removeAction(Action::attack);
}
void InputSystem::saveGame(ecs::ECS &ecs)
{
    ecs.getSystem<PersistenceSystem>().save(ecs);
}
void InputSystem::loadGame(ecs::ECS &ecs)
{
    ecs.getSystem<PersistenceSystem>().load(ecs);
}
void InputSystem::startInteraction(ecs::EntityId playerId) {
    auto &actionState = getComponent<ActionState>(playerId);
    actionState.addAction(Action::interact);
}
void InputSystem::stopInteraction(ecs::EntityId playerId) {
    auto &actionState = getComponent<ActionState>(playerId);
    actionState.removeAction(Action::interact);
}
