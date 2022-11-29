//
// Created by Oskar Neuhuber on 12.11.22.
//

#pragma once
#include "StateMachine.h"

class ChaseState;
class AttackState;
class PatrolState;

class EnemyState : public State {
  public:
    EnemyState(ecs::EntityId target, ecs::EntityId enemy) : target(target), enemy(enemy) {}

  protected:
    ecs::EntityId target;
    ecs::EntityId enemy;
};

class AttackState : public EnemyState {
  public:
    using EnemyState::EnemyState;
    std::unique_ptr<State> update(const StateSystem &system, sf::Time dt) override;
};

class ChaseState : public EnemyState {
  public:
    using EnemyState::EnemyState;
    std::unique_ptr<State> update(const StateSystem &system, sf::Time dt) override;
};

class PatrolState : public EnemyState {
  public:
    using EnemyState::EnemyState;
    std::unique_ptr<State> update(const StateSystem &system, sf::Time dt) override;
};
