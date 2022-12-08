//
// Created by Kristina Magnussen on 07.12.2022
//

#pragma once
#include "StateMachine.h"


class PlayState;
class PauseState; 

class GameState : public State {
  public:
    GameState(ecs::EntityId menu) : menu(menu) {}

  protected:
    ecs::EntityId menu;
};

class PlayState : public GameState {
  public:
    using GameState::GameState;
    std::unique_ptr<State> update(const StateSystem &system, sf::Time dt) override;
};

class PauseState : public GameState {
  public:
    using GameState::GameState;
    std::unique_ptr<State> update(const StateSystem &system, sf::Time dt) override;
};

