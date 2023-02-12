//
// Created by chris on 08.11.2022.
//

#include "InputSystem.h"
#include <algorithm>

void InputSystem::update(ecs::ECS &ecs, sf::RenderWindow &window, Game &game)
{
    auto playerId = game.getPlayer();
    auto menu = game.getMenu();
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
            case sf::Keyboard::I:
                startInteraction(playerId);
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
            case sf::Keyboard::Tab:
                game.debug = !game.debug;
                break;
            case sf::Keyboard::Escape:
                pauseGame(game.getMenu());
                break;
            case sf::Keyboard::Up:
                stopAttack(playerId);
                break;
            case sf::Keyboard::I:
                stopInteraction(playerId);
                break;
            case sf::Keyboard::M:
                callMap(game.getWorldmap());
                break;
            default:
                break;
            }
        } break;
        case sf::Event::MouseButtonPressed: {
            switch (event.mouseButton.button) {
            case (sf::Mouse::Left):
                posMouse = sf::Mouse::getPosition(window);
                mouseCoord = window.mapPixelToCoords(posMouse, getComponent<MenuGraphical>(menu).view);
                clickButton(ecs, menu, playerId, mouseCoord, window, game);
                break;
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

void InputSystem::callMap(ecs::EntityId worldmap)
{
    auto &state = getComponent<WorldmapState>(worldmap);

    switch (state) {
    case (WorldmapState::hidden):
        state = WorldmapState::visible;
        break;
    case (WorldmapState::visible):
        state = WorldmapState::hidden;
        break;
    default:
        break;
    }
}

void InputSystem::clickButton(ecs::ECS &ecs, ecs::EntityId menu, ecs::EntityId playerId, sf::Vector2f mouseCoord,
                              sf::RenderWindow &window, Game &game)
{
    auto &state = getComponent<CurrentState>(menu);
    auto &menuGraphical = getComponent<MenuGraphical>(menu);

    switch (state) {
    case (CurrentState::paused):
        if (menuGraphical.continueButton.getGlobalBounds().contains(mouseCoord)) {
            state = CurrentState::playing;

        } else if (menuGraphical.goMainButton.getGlobalBounds().contains(mouseCoord)) {
            state = CurrentState::mainMenu;

        } else if (menuGraphical.inventoryButton.getGlobalBounds().contains(mouseCoord)) {
            state = CurrentState::inventoryMenu;

        } else if (menuGraphical.statsButton.getGlobalBounds().contains(mouseCoord)) {
            state = CurrentState::statsMenu;
        }
        break;
    case (CurrentState::mainMenu):
        if (menuGraphical.exitButton.getGlobalBounds().contains(mouseCoord)) {
            window.close();
        } else if (menuGraphical.newGameButton.getGlobalBounds().contains(mouseCoord)) {
            game.newGame();
            state = CurrentState::playing;
        } else if (menuGraphical.loadGameButton.getGlobalBounds().contains(mouseCoord)) {
            game.load();
            state = CurrentState::playing;
        }
        break;
    case (CurrentState::statsMenu):
        if (menuGraphical.backButton.getGlobalBounds().contains(mouseCoord)) {
            state = CurrentState::paused;
        }
        break;
    case (CurrentState::inventoryMenu):
        if (menuGraphical.backButton.getGlobalBounds().contains(mouseCoord)) {
            state = CurrentState::paused;
        }
        else if (menuGraphical.foodButton.getGlobalBounds().contains(mouseCoord)) {
            auto &inventory = ecs.getComponent<Inventory>(playerId);

            if (std::find_if(inventory.items.begin(), inventory.items.end(), [](std::unique_ptr<Item> const& pi){return pi->entityName == "Heart";}) != inventory.items.end()) {
                std::cout << "Consume food" << std::endl;
                auto &playerHealth = ecs.getComponent<Health>(playerId);
                if (playerHealth.current + 20 > playerHealth.max) {
                    playerHealth.current = playerHealth.max;
                } else {
                    playerHealth.current = playerHealth.current + 20;
                }

                int eraseCount = 1;
                std::erase_if(inventory.items, [&eraseCount](std::unique_ptr<Item> const& pi){
                    return pi->entityName == "Heart" && eraseCount-- > 0;
                });
            }
        }

        else if (menuGraphical.shoesButton.getGlobalBounds().contains(mouseCoord)) {
            auto &inventory = ecs.getComponent<Inventory>(playerId);


            if (std::find_if(inventory.items.begin(), inventory.items.end(), [](std::unique_ptr<Item> const& pi){return pi->entityName == "Jump";}) != inventory.items.end()) {
                std::cout << "Consume jump" << std::endl;
                auto &doubleJump = ecs.getComponent<DoubleJump>(playerId);
                doubleJump.doubleJump = true;

                int eraseCount = 1;
                std::erase_if(inventory.items, [&eraseCount](std::unique_ptr<Item> const& pi){
                    return pi->entityName == "Jump" && eraseCount-- > 0;
                });
            }
        }

        break;
    case (CurrentState::gameWon):
        if (menuGraphical.mainButton.getGlobalBounds().contains(mouseCoord)) {
            state = CurrentState::mainMenu;
        }
        break;
    case (CurrentState::playerDead):
        if (menuGraphical.mainButton.getGlobalBounds().contains(mouseCoord)) {
            state = CurrentState::mainMenu;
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
    auto doubleJump = getComponent<DoubleJump>(playerId);


    if (!actionState.isInAction(Action::jump) && !actionState.isInAction(Action::doubleJump)
        && collisionState.groundCollision) {
        physics.force.y = -1.0f * physics.movingForce.y;
        physics.jumpCurrentForceDuration = sf::Time::Zero;
        physics.currentDoubleJumpTimer = physics.doubleJumpDuration;
        actionState.addAction(Action::jump);
    }

    // else if (actionState.isInAction(Action::jump) && !actionState.isInAction(Action::doubleJump) && physics.jumpCount
    // > 1)
    else if (doubleJump.doubleJump && actionState.isInAction(Action::jump) && !actionState.isInAction(Action::doubleJump)
             && physics.currentDoubleJumpTimer > sf::Time::Zero) {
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

void InputSystem::stopAttack(ecs::EntityId playerId)
{
    auto &actionState = getComponent<ActionState>(playerId);
    actionState.removeAction(Action::attack);
}

void InputSystem::startInteraction(ecs::EntityId playerId)
{
    auto &actionState = getComponent<ActionState>(playerId);
    actionState.addAction(Action::interact);
}
void InputSystem::stopInteraction(ecs::EntityId playerId)
{
    auto &actionState = getComponent<ActionState>(playerId);
    actionState.removeAction(Action::interact);
}
