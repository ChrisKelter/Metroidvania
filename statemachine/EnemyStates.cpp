//
// Created by Oskar Neuhuber on 12.11.22.
//

#include "EnemyStates.h"
#include "../MathUtil.h"

std::unique_ptr<State> PatrolState::update(const StateSystem &system, sf::Time dt)
{
    system.findComponent<Action>(enemy) = Action::moveRight;

    const auto enemyBounds = system.findComponent<Collider>(enemy)->getGlobalBounds();
    const auto targetBounds = system.findComponent<Collider>(target)->getGlobalBounds();

    auto &patrol = system.findComponent<Patrol>(enemy);

    auto vision = sf::CircleShape(patrol.visionRange);
    vision.setPosition(MathUtil::center(enemyBounds) - sf::Vector2f(patrol.visionRange, patrol.visionRange));

    if (MathUtil::intersects(vision, targetBounds)) {
        //std::cout << "Target in vision range -> Chasing" << std::endl;
        return std::make_unique<ChaseState>(target, enemy);
    }

    auto &velocity = system.findComponent<Velocity>(enemy);
    patrol.totalTime += dt;
    if (patrol.totalTime >= patrol.switchTime) {
        patrol.totalTime -= patrol.switchTime;
        patrol.speed = -patrol.speed;
    }
    velocity.x = patrol.speed;

    return std::make_unique<PatrolState>(*this);
}

std::unique_ptr<State> ChaseState::update(const StateSystem &system, sf::Time dt __attribute__((unused)))
{
    system.findComponent<Action>(enemy) = Action::run;

    const auto &enemyCollider = system.findComponent<Collider>(enemy);
    const auto &targetCollider = system.findComponent<Collider>(target);
    const auto enemyBounds = enemyCollider->getGlobalBounds();
    const auto targetBounds = targetCollider->getGlobalBounds();
    const auto distanceToTarget = MathUtil::distance(enemyBounds, targetBounds);

    const auto attackRange = system.findComponent<Attack>(enemy).range;

    if (distanceToTarget <= attackRange) {
        std::cout << "Distance " << distanceToTarget << " <= " << attackRange << " -> Attacking" << std::endl;
        return std::make_unique<AttackState>(target, enemy);
    }

    const auto &chase = system.findComponent<Chase>(enemy);
    const auto chaseRange = chase.range;
    if (distanceToTarget > chaseRange) {
        //std::cout << "Distance " << distanceToTarget << " > " << chaseRange << " -> Patrolling" << std::endl;
        return std::make_unique<PatrolState>(target, enemy);
    }

    auto &velocity = system.findComponent<Velocity>(enemy);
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
        system.findComponent<Action>(enemy) = Action::none;
    }

    return std::make_unique<ChaseState>(*this);
}

std::unique_ptr<State> AttackState::update(const StateSystem &system, sf::Time dt __attribute__((unused)))
{
    system.findComponent<Action>(enemy) = Action::attack;

    const auto enemyBounds = system.findComponent<Collider>(enemy)->getGlobalBounds();
    const auto targetBounds = system.findComponent<Collider>(target)->getGlobalBounds();
    const auto distanceToTarget = MathUtil::distance(enemyBounds, targetBounds);
    auto &attack = system.findComponent<Attack>(enemy);

    if (distanceToTarget > attack.range) {
        //std::cout << "Distance " << distanceToTarget << " > " << attack.range << " -> Chasing" << std::endl;
        return std::make_unique<ChaseState>(target, enemy);
    }

    // stop moving if we are in range
    auto &velocity = system.findComponent<Velocity>(enemy);
    velocity.x = 0;

    attack.currentCooldown -= dt;
    if (attack.currentCooldown > sf::Time::Zero) {
        return std::make_unique<AttackState>(*this);
    }

    attack.currentCooldown = attack.cooldown;

    auto &targetHealth = system.findComponent<Health>(target);
    targetHealth.health -= attack.damage;
    //std::cout << "Attacking -> Player health: " << targetHealth.health << std::endl;
    if (targetHealth.health <= 0) {
        std::cout << "Player died" << std::endl;
        // game over
        //return std::make_unique<PatrolState>(target, enemy);
    }
    return std::make_unique<AttackState>(*this);
}
