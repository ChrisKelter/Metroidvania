//
// Created by one on 07.02.2023.
//

#include "../MathUtil.h"
#include "../components/ActionState.h"
#include "EnemyStates.h"
#include <random>
namespace BossEnemy {

std::unique_ptr<State> PatrolState::update(const ecs::ECS &ecs, sf::Time dt)
{

    const auto enemyBounds = ecs.getComponent<Collider>(enemy)->getGlobalBounds();
    const auto targetBounds = ecs.getComponent<Collider>(target)->getGlobalBounds();
    auto &patrol = ecs.getComponent<Patrol>(enemy);

    // if in vision range, start to follow
    if (MathUtil::isInRange(patrol.visionRange, enemyBounds, targetBounds)) {
        printf("PatrolState: In vision range, start to follow\n");
        return std::make_unique<ChaseState>(target, enemy);
    }

    // otherwise move left or right
    ecs.getComponent<ActionState>(enemy).clearAndAddAction(Action::moveRight);
    patrol.totalTime += dt;
    if (patrol.totalTime >= patrol.switchTime) {
        patrol.totalTime -= patrol.switchTime;
        patrol.speed = -patrol.speed;
    }
    auto &velocity = ecs.getComponent<Velocity>(enemy);
    velocity.x = patrol.speed;

    return std::make_unique<PatrolState>(*this);
}

std::unique_ptr<State> ChaseState::update(const ecs::ECS &ecs, sf::Time dt)
{
    const auto enemyBounds = ecs.getComponent<Collider>(enemy)->getGlobalBounds();
    const auto targetBounds = ecs.getComponent<Collider>(target)->getGlobalBounds();

    // if not in range anymore, start to patrol again
    const auto chase = ecs.getComponent<Chase>(enemy);
    if (!MathUtil::isInRange(chase.range, enemyBounds, targetBounds)) {
        printf("ChaseState: Not in range anymore, start to patrol again\n");
        return std::make_unique<PatrolState>(target, enemy);
    }

    // if in attack range, start to attack
    auto attack = ecs.getComponent<MeleeAttack>(enemy);
    if (MathUtil::isInRange(attack.range, enemyBounds, targetBounds)) {
        // randomize attack
        std::default_random_engine generator{std::random_device{}()};
        std::uniform_real_distribution<float> distribution(0, 1);
        auto random = distribution(generator);
        if (random < 0.8) {
            printf("ChaseState: Start to melee attack\n");
            return std::make_unique<MeleeAttackState>(target, enemy);
        }else{
            printf("ChaseState: Start to spell attack\n");
            return std::make_unique<SpellAttackState>(target, enemy);
        }
    }



    // otherwise move towards the target
    ecs.getComponent<ActionState>(enemy).clearAndAddAction(Action::run);

    const auto enemyCenter = enemyBounds.left + enemyBounds.width / 2;
    const auto targetCenter = targetBounds.left + targetBounds.width / 2;

    auto &velocity = ecs.getComponent<Velocity>(enemy);
    if (enemyCenter < targetCenter) {
        velocity.x = chase.speed;
    } else {
        velocity.x = -chase.speed;
    }

    // prevent spinning if the target is directly above or below the enemy
    if (enemyCenter < targetCenter + 15 && enemyCenter > targetCenter - 15) {
        velocity.x = 0;
        ecs.getComponent<ActionState>(enemy).clear();
    }

    return std::make_unique<ChaseState>(*this);
}

std::unique_ptr<State> MeleeAttackState::update(const ecs::ECS &ecs, sf::Time dt)
{
    const auto enemyBounds = ecs.getComponent<Collider>(enemy)->getGlobalBounds();
    const auto targetBounds = ecs.getComponent<Collider>(target)->getGlobalBounds();

    // if not in attack range, start to follow
    auto &attack = ecs.getComponent<MeleeAttack>(enemy);
    if (!MathUtil::isInRange(attack.range, enemyBounds, targetBounds)) {
        printf("Not in range anymore, start to follow\n");
        return std::make_unique<ChaseState>(target, enemy);
    }

    // otherwise attack
    ecs.getComponent<ActionState>(enemy).clearAndAddAction(Action::attack);
    auto &velocity = ecs.getComponent<Velocity>(enemy);
    velocity.x = 0;

    attack.currentCooldown -= dt;
    if (attack.currentCooldown > sf::Time::Zero) {
        return std::make_unique<MeleeAttackState>(*this);
    }
    attack.currentCooldown = attack.cooldown;

    auto &targetHealth = ecs.getComponent<Health>(target);
    targetHealth.current -= attack.damage;
    std::cout << "Attacking -> Player current: " << targetHealth.current << std::endl;
    return std::make_unique<ChaseState>(target, enemy);
}

std::unique_ptr<State> SpellAttackState::update(const ecs::ECS &ecs, sf::Time dt)
{
    const auto enemyBounds = ecs.getComponent<Collider>(enemy)->getGlobalBounds();
    const auto targetBounds = ecs.getComponent<Collider>(target)->getGlobalBounds();

    // if not in attack range, start to follow
    auto &attack = ecs.getComponent<MeleeAttack>(enemy);
    if (!MathUtil::isInRange(attack.range, enemyBounds, targetBounds)) {
        printf("Not in range anymore, start to follow\n");
        return std::make_unique<ChaseState>(target, enemy);
    }

    ecs.getComponent<ActionState>(enemy).clearAndAddAction(Action::spell);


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

    attack.currentCooldown -= dt;
    if (attack.currentCooldown > sf::Time::Zero) {
        return std::make_unique<SpellAttackState>(*this);
    }
    attack.currentCooldown = attack.cooldown;

    // create projectile
    const auto &projectile = ecs.getComponent<RangedAttack>(enemy);
    const auto &bulletGenerator = ecs.getComponent<ProjectileGenerator>(enemy);
    const sf::Vector2f &targetPosition = MathUtil::center(targetBounds);
    const sf::Vector2f &startPosition = targetPosition + sf::Vector2f(0, -200);
    bulletGenerator.generate(startPosition, targetPosition, projectile);

    return std::make_unique<ChaseState>(target, enemy);
}

} // namespace BossEnemy
