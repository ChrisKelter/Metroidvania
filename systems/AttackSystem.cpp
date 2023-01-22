//
// Created by Oskar Neuhuber on 11.12.22.
//

#include "AttackSystem.h"
#include "../components/ActionState.h"
#include "../components/components.h"
void AttackSystem::update(const ecs::EntityId playerId, ecs::ECS &ecs, const sf::Time dt)
{
    const auto action = ecs.getComponent<Action>(playerId);
    auto actionState = ecs.getComponent<ActionState>(playerId);
    if (!actionState.inAction(Action::attack))
        return ;

    if (action != Action::attack)
        return;

    auto &attack = ecs.getComponent<MeleeAttack>(playerId);

    if(attack.currentCooldown > sf::Time::Zero){
        attack.currentCooldown -= dt;
        return;
    }

    const auto playerCollider = ecs.getComponent<Collider>(playerId);

    const auto facingLeft = playerCollider->getScale().x < 0;

    auto playerBounds = playerCollider->getGlobalBounds();


    auto left = playerBounds.left + (facingLeft ? -attack.range : playerBounds.width);

    sf::FloatRect attackBounds{
        left,
        playerBounds.top, attack.range,
        playerBounds.height};

    for (const auto &entity : entities) {
        const auto entityBounds = getComponent<Collider>(entity)->getGlobalBounds();

        if(!entityBounds.intersects(attackBounds))
            continue;

        auto &health = getComponent<Health>(entity);
        health.current -= attack.damage;
        attack.currentCooldown = attack.cooldown;
        if(health.current <= 0){
            std::cout << "Enemy died " << entity << std::endl;
        }
    }

}
