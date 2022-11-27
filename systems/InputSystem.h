//
// Created by chris on 08.11.2022.
//

#ifndef CPP_METROIDVANIA_INPUTSYSTEM_H
#define CPP_METROIDVANIA_INPUTSYSTEM_H

#include "../ecs/ECS.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include "BounceSystem.h"
#include "PositionSystem.h"
#include "../components/AnimatedSprite.h"


enum Move {
    start,
    stop
};


class InputSystem : public ecs::System {
  public:
    void update(sf::RenderWindow &window, unsigned long playerId);
    void setBounceSystem(std::shared_ptr<BounceSystem> ptr) {this->bounceSystem = std::move(ptr); }
    void setPositionSystem(std::shared_ptr<PositionSystem> ptr) { positionSystem = std::move(ptr); }

  private:
    std::shared_ptr<BounceSystem> bounceSystem;
    std::shared_ptr<PositionSystem> positionSystem;
    // methods
    void moveLeft(Move move, unsigned long  playerId);
    void moveRight(Move move, unsigned long playerId);
    void jump(unsigned long playerId);
    static bool isJumping(Action action);

};

#endif // CPP_METROIDVANIA_INPUTSYSTEM_H
