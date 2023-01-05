//
// Created by Oskar Neuhuber on 12.11.22.
//

#include "EnemyStates.h"
#include "../MathUtil.h"

std::unique_ptr<State> PatrolState::update(const ecs::ECS &ecs, sf::Time dt)
{
    ecs.getComponent<Action>(enemy) = Action::moveRight;

    const auto enemyBounds = ecs.getComponent<Collider>(enemy)->getGlobalBounds();
    const auto targetBounds = ecs.getComponent<Collider>(target)->getGlobalBounds();

    auto &patrol = ecs.getComponent<Patrol>(enemy);

    auto vision = sf::CircleShape(patrol.visionRange);
    vision.setPosition(MathUtil::center(enemyBounds) - sf::Vector2f(patrol.visionRange, patrol.visionRange));

    if (MathUtil::intersects(vision, targetBounds)) {
        std::cout << "Target in vision range -> Chasing" << std::endl;
        return std::make_unique<ChaseState>(target, enemy);
    }

    auto &velocity = ecs.getComponent<Velocity>(enemy);
    patrol.totalTime += dt;
    if (patrol.totalTime >= patrol.switchTime) {
        patrol.totalTime -= patrol.switchTime;
        patrol.speed = -patrol.speed;
    }
    velocity.x = patrol.speed;

    return std::make_unique<PatrolState>(*this);
}

std::unique_ptr<State> ChaseState::update(const ecs::ECS &ecs, sf::Time dt __attribute__((unused)))
{
    ecs.getComponent<Action>(enemy) = Action::run;

    const auto &enemyCollider = ecs.getComponent<Collider>(enemy);
    const auto &targetCollider = ecs.getComponent<Collider>(target);
    const auto enemyBounds = enemyCollider->getGlobalBounds();
    const auto targetBounds = targetCollider->getGlobalBounds();
    const auto distanceToTarget = MathUtil::distance(enemyBounds, targetBounds);

    const auto attackRange = ecs.getComponent<Attack>(enemy).range;

    if (distanceToTarget <= attackRange) {
        std::cout << "Distance " << distanceToTarget << " <= " << attackRange << " -> Attacking" << std::endl;
        return std::make_unique<AttackState>(target, enemy);
    }

    const auto &chase = ecs.getComponent<Chase>(enemy);
    const auto chaseRange = chase.range;
    if (distanceToTarget > chaseRange) {
        std::cout << "Distance " << distanceToTarget << " > " << chaseRange << " -> Patrolling" << std::endl;
        return std::make_unique<PatrolState>(target, enemy);
    }

    auto &velocity = ecs.getComponent<Velocity>(enemy);
    const auto enemyCenter = enemyBounds.left + enemyBounds.width / 2;
    const auto targetCenter = targetBounds.left + targetBounds.width / 2;

    if (enemyCenter < targetCenter) {
        velocity.x = chase.speed;
    } else {
        velocity.x = -chase.speed;
    }

    // prevent spinning if the target is directly above or below the enemy
    if (enemyCenter < targetCenter + 1 && enemyCenter > targetCenter - 1) {
        velocity.x = 0;
        ecs.getComponent<Action>(enemy) = Action::none;
    }

    return std::make_unique<ChaseState>(*this);
}

std::unique_ptr<State> AttackState::update(const ecs::ECS &ecs, sf::Time dt __attribute__((unused)))
{
    ecs.getComponent<Action>(enemy) = Action::attack;

    const auto enemyBounds = ecs.getComponent<Collider>(enemy)->getGlobalBounds();
    const auto targetBounds = ecs.getComponent<Collider>(target)->getGlobalBounds();
    const auto distanceToTarget = MathUtil::distance(enemyBounds, targetBounds);
    auto &attack = ecs.getComponent<Attack>(enemy);

    if (distanceToTarget > attack.range) {
        std::cout << "Distance " << distanceToTarget << " > " << attack.range << " -> Chasing" << std::endl;
        return std::make_unique<ChaseState>(target, enemy);
    }

    // stop moving if we are in range
    auto &velocity = ecs.getComponent<Velocity>(enemy);
    velocity.x = 0;

    attack.currentCooldown -= dt;
    if (attack.currentCooldown > sf::Time::Zero) {
        return std::make_unique<AttackState>(*this);
    }

    attack.currentCooldown = attack.cooldown;

    auto &targetHealth = ecs.getComponent<Health>(target);
    targetHealth.current -= attack.damage;
    std::cout << "Attacking -> Player current: " << targetHealth.current << std::endl;
    return std::make_unique<AttackState>(*this);
}

namespace RangedEnemy {
std::unique_ptr<State> AttackState::update(const ecs::ECS &ecs, sf::Time dt)
{
    // if enemy in flee range
    return std::make_unique<FleeState>(target, enemy);

    // attack

    return std::make_unique<AttackState>(*this);
}
std::unique_ptr<State> FleeState::update(const ecs::ECS &ecs, sf::Time dt)
{
    // if enemy not in flee range
    return std::make_unique<AttackState>(target, enemy);

    // run away from enemy

    return std::make_unique<FleeState>(*this);
}
std::unique_ptr<State> LookoutState::update(const ecs::ECS &ecs, sf::Time dt)
{
    // if enemy in attacke range
    return std::make_unique<AttackState>(target, enemy);

    // turn left / right periodically

    return std::make_unique<LookoutState>(*this);
}
} // namespace RangedEnemy
