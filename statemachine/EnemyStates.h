//
// Created by Oskar Neuhuber on 12.11.22.
//

#pragma once
#include "StateMachine.h"

class EnemyState : public State {
  public:
    EnemyState(ecs::EntityId target, ecs::EntityId enemy) : target(target), enemy(enemy) {}

  protected:
    ecs::EntityId target;
    ecs::EntityId enemy;
};

namespace MeleeEnemy {
class AttackState : public EnemyState {
  public:
    using EnemyState::EnemyState;
    std::unique_ptr<State> update(const ecs::ECS &ecs, sf::Time dt) override;
};

class ChaseState : public EnemyState {
  public:
    using EnemyState::EnemyState;
    std::unique_ptr<State> update(const ecs::ECS &ecs, sf::Time dt) override;
};

class PatrolState : public EnemyState {
  public:
    using EnemyState::EnemyState;
    std::unique_ptr<State> update(const ecs::ECS &ecs, sf::Time dt) override;
};
}

namespace RangedEnemy {
class AttackState : public EnemyState {
  public:
    using EnemyState::EnemyState;
    std::unique_ptr<State> update(const ecs::ECS &ecs, sf::Time dt) override;
};

class FleeState : public EnemyState {
  public:
    using EnemyState::EnemyState;
    std::unique_ptr<State> update(const ecs::ECS &ecs, sf::Time dt) override;
};

class PatrolState : public EnemyState {
  public:
    using EnemyState::EnemyState;
    std::unique_ptr<State> update(const ecs::ECS &ecs, sf::Time dt) override;
};
}

namespace BossEnemy {
class MeleeAttackState : public EnemyState {
  public:
    using EnemyState::EnemyState;
    std::unique_ptr<State> update(const ecs::ECS &ecs, sf::Time dt) override;
};

class SpellAttackState : public EnemyState {
  public:
    using EnemyState::EnemyState;
    std::unique_ptr<State> update(const ecs::ECS &ecs, sf::Time dt) override;
};

class PatrolState : public EnemyState {
  public:
    using EnemyState::EnemyState;
    std::unique_ptr<State> update(const ecs::ECS &ecs, sf::Time dt) override;
};

class ChaseState : public EnemyState {
  public:
    using EnemyState::EnemyState;
    std::unique_ptr<State> update(const ecs::ECS &ecs, sf::Time dt) override;
};
} // namespace RangedEnemy
