//
// Created by chris on 08.11.2022.
//

#ifndef CPP_METROIDVANIA_INPUTSYSTEM_H
#define CPP_METROIDVANIA_INPUTSYSTEM_H

#include "../components/AnimatedSprite.h"
#include "../components/MenuWindow.h"
#include "../components/components.h"
#include "../components/MenuGraphical.h"
#include "../ecs/ECS.h"
#include "PersistenceSystem.h"
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System.hpp>
#include "../components/ActionState.h"

enum Move {
    start,
    stop
};


class InputSystem : public ecs::System {
  public:
    void update(sf::RenderWindow &window, ecs::EntityId playerId, ecs::EntityId menu, bool& debug, ecs::ECS &ecs);

  private:
    // methods
    void moveLeft(Move move, ecs::EntityId  playerId);
    void moveRight(Move move, ecs::EntityId playerId);
    void jump(ecs::EntityId playerId);
    void pauseGame(ecs::EntityId menu);
    void clickButton(ecs::EntityId menu, sf::Vector2f mouseCoord, sf::RenderWindow &window);
    void hoverButton(ecs::EntityId menu, sf::Vector2f mouseCoord); 

    void startAttack(ecs::EntityId playerId);
    void stopAttack(ecs::EntityId playerId);
    static void saveGame(ecs::ECS &ecs);
    static void loadGame(ecs::ECS &ecs);
    void startInteraction(ecs::EntityId playerId);
    void stopInteraction(ecs::EntityId playerId);
};

#endif // CPP_METROIDVANIA_INPUTSYSTEM_H
