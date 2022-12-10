//
// Created by Oskar Neuhuber on 12.11.22.
//
#pragma once
#include "../components/components.h"
#include "../ecs/ECS.h"
#include "../systems/StateSystem.h"
#include <utility>

class State;
class StateMachine;
class StateSystem;
class State {
  public:
    virtual std::unique_ptr<State> update(const ecs::ECS &ecs, sf::Time dt) = 0;
    virtual ~State() = default;
};

class StateMachine {
    std::unique_ptr<State> currentState;

  public:
    explicit StateMachine(State *initialState) : currentState(initialState) {}
    void update(const ecs::ECS &ecs, sf::Time dt) { currentState = currentState->update(ecs, dt); }

};
