//
// Created by one on 07.02.2023.
//

#include "EnemyStates.h"
namespace BossEnemy {
std::unique_ptr<State> MeleeAttackState::update(const ecs::ECS &ecs, sf::Time dt)
{
    return std::make_unique<MeleeAttackState>(*this);
}

std::unique_ptr<State> SpellAttackState::update(const ecs::ECS &ecs, sf::Time dt)
{
    return std::make_unique<SpellAttackState>(*this);
}

std::unique_ptr<State> PatrolState::update(const ecs::ECS &ecs, sf::Time dt)
{
    return std::make_unique<PatrolState>(*this);
}

std::unique_ptr<State> ChaseState::update(const ecs::ECS &ecs, sf::Time dt)
{
    return std::make_unique<ChaseState>(*this);
}

} // namespace BossEnemy
