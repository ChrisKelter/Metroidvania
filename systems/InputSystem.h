//
// Created by chris on 08.11.2022.
//

#ifndef CPP_METROIDVANIA_INPUTSYSTEM_H
#define CPP_METROIDVANIA_INPUTSYSTEM_H

#include "../components/InventoryWindow.h"
#include "../components/AnimatedSprite.h"
#include "../components/components.h"
#include "../components/MenuGraphical.h"
#include "../ecs/ECS.h"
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
    void update(sf::RenderWindow &window, ecs::EntityId playerId, ecs::EntityId menu, bool& debug);

  private:
    // methods
    void moveLeft(Move move, ecs::EntityId  playerId);
    void moveRight(Move move, ecs::EntityId playerId);
    void jump(ecs::EntityId playerId);
    static bool isJumping(Action action);
    void pauseGame(ecs::EntityId menu);
    void clickButton(ecs::EntityId menu, sf::Vector2f mouseCoord, sf::RenderWindow &window);
    void hoverButton(ecs::EntityId menu, sf::Vector2f mouseCoord); 

    void attack(ecs::EntityId playerId);
};

#endif // CPP_METROIDVANIA_INPUTSYSTEM_H
