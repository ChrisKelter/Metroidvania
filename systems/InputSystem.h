//
// Created by chris on 08.11.2022.
//

#ifndef CPP_METROIDVANIA_INPUTSYSTEM_H
#define CPP_METROIDVANIA_INPUTSYSTEM_H

#include "../Game.h"
#include "../components/ActionState.h"
#include "../components/AnimatedSprite.h"
#include "../components/components.h"
#include "../components/MenuGraphical.h"
#include "../ecs/ECS.h"
#include "PersistenceSystem.h"
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System.hpp>

enum Move {
    start,
    stop
};


class InputSystem : public ecs::System {
  public:
    void update(ecs::ECS &ecs, sf::RenderWindow &window, Game& game);

  private:
    // methods
    void moveLeft(Move move, ecs::EntityId  playerId);
    void moveRight(Move move, ecs::EntityId playerId);
    void jump(ecs::EntityId playerId);
    void pauseGame(ecs::EntityId menu);
    void clickButton(ecs::ECS &ecs, ecs::EntityId menu, ecs::EntityId playerId, sf::Vector2f mouseCoord, sf::RenderWindow &window, Game &game);
    void hoverButton(ecs::EntityId menu, sf::Vector2f mouseCoord);
    void callMap(ecs::EntityId worldmap);

    void startAttack(ecs::EntityId playerId);
    void stopAttack(ecs::EntityId playerId);
    void startInteraction(ecs::EntityId playerId);
    void stopInteraction(ecs::EntityId playerId);

    template <typename T>
    T findFirstItem(const Inventory& inventory);
};

#endif // CPP_METROIDVANIA_INPUTSYSTEM_H
