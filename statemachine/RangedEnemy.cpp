//
// Created by Oskar Neuhuber on 12.11.22.
//

#include "../MathUtil.h"
#include "../builder/ProjectileBuilder.h"
#include "../components/ActionState.h"
#include "EnemyStates.h"

namespace RangedEnemy {
std::unique_ptr<State> AttackState::update(const ecs::ECS &ecs, sf::Time dt)
{
    ecs.getComponent<Action>(enemy) = Action::attack;
    ecs.getComponent<ActionState>(enemy).clearAndAddAction(Action::attack);

    const auto enemyBounds = ecs.getComponent<Collider>(enemy)->getGlobalBounds();
    const auto targetBounds = ecs.getComponent<Collider>(target)->getGlobalBounds();
    const auto distanceToTarget = MathUtil::distance(enemyBounds, targetBounds);

    // check if enemy in flee range
    const auto flee = ecs.getComponent<Flee>(enemy);
    if (distanceToTarget < flee.range) {
        return std::make_unique<FleeState>(target, enemy);
    }

    // turn to target
    auto &velocity = ecs.getComponent<Velocity>(enemy);
    const auto enemyCenter = enemyBounds.left + enemyBounds.width / 2;
    const auto targetCenter = targetBounds.left + targetBounds.width / 2;
    bool lookRight = enemyCenter < targetCenter;
    if (lookRight) {
        velocity.x = 0.01;
    } else {
        velocity.x = -0.01;
    }

    // check cooldown
    auto &attack = ecs.getComponent<RangedAttack>(enemy);
    attack.currentCooldown -= dt;
    if (attack.currentCooldown > sf::Time::Zero) {
        return std::make_unique<AttackState>(*this);
    }
    attack.currentCooldown = attack.cooldown;

    // create projectile
    const auto &projectile = ecs.getComponent<RangedAttack>(enemy);
    const auto &bulletGenerator = ecs.getComponent<BulletGenerator>(enemy);
    const sf::Vector2f &startPosition = MathUtil::center(enemyBounds) + sf::Vector2f((lookRight ? enemyBounds.width/2 : - enemyBounds.width/2),0);
    const sf::Vector2f &targetPosition = MathUtil::center(targetBounds);
    bulletGenerator.generate(startPosition, targetPosition, projectile);

    return std::make_unique<AttackState>(*this);
}

std::unique_ptr<State> FleeState::update(const ecs::ECS &ecs, sf::Time dt __attribute__((unused)))
{
    ecs.getComponent<Action>(enemy) = Action::run;
    ecs.getComponent<ActionState>(enemy).clearAndAddAction(Action::run);

    const auto enemyBounds = ecs.getComponent<Collider>(enemy)->getGlobalBounds();
    const auto targetBounds = ecs.getComponent<Collider>(target)->getGlobalBounds();
    const auto distanceToTarget = MathUtil::distance(enemyBounds, targetBounds);

    // if enemy not in flee range
    const auto flee = ecs.getComponent<Flee>(enemy);
    if (distanceToTarget > flee.range) {
        return std::make_unique<AttackState>(target, enemy);
    }
    // run away from enemy
    auto &velocity = ecs.getComponent<Velocity>(enemy);
    const auto enemyCenter = enemyBounds.left + enemyBounds.width / 2;
    const auto targetCenter = targetBounds.left + targetBounds.width / 2;

    if (enemyCenter < targetCenter) {
        velocity.x = -flee.speed;
    } else {
        velocity.x = flee.speed;
    }

    return std::make_unique<FleeState>(*this);
}
std::unique_ptr<State> PatrolState::update(const ecs::ECS &ecs, sf::Time dt)
{
    ecs.getComponent<Action>(enemy) = Action::moveRight;
    ecs.getComponent<ActionState>(enemy).clearAndAddAction(Action::moveRight);

    const auto enemyBounds = ecs.getComponent<Collider>(enemy)->getGlobalBounds();
    const auto targetBounds = ecs.getComponent<Collider>(target)->getGlobalBounds();
    const auto distanceToTarget = MathUtil::distance(enemyBounds, targetBounds);

    // if enemy in attacke range
    const auto attack = ecs.getComponent<RangedAttack>(enemy);
    if (distanceToTarget < attack.range) {
        return std::make_unique<AttackState>(target, enemy);
    }

    // turn left / right periodically

    auto &patrol = ecs.getComponent<Patrol>(enemy);
    auto &velocity = ecs.getComponent<Velocity>(enemy);
    patrol.totalTime += dt;
    if (patrol.totalTime >= patrol.switchTime) {
        patrol.totalTime -= patrol.switchTime;
        patrol.speed = -patrol.speed;
    }
    velocity.x = patrol.speed;

    return std::make_unique<PatrolState>(*this);
}
} // namespace RangedEnemy
