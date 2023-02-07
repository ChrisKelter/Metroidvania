//
// Created by Oskar Neuhuber on 30.10.22.
//

#include "SpriteSystem.h"
#include "../components/ActionState.h"
void SpriteSystem::update(sf::Time dt, const ecs::ECS &ecs, std::vector<ecs::EntityId> tiles)
{
    for (auto entity : entities) {
        auto &sprite = getComponent<AnimatedSprite>(entity);
        const auto actionState = getComponent<ActionState>(entity);

        if (actionState.isInAction(Action::moveRight) || actionState.isInAction(Action::moveLeft)) {
            sprite.startAnimation(Animations::Walk, ecs, tiles);
        }

        else if (actionState.isInAction(Action::run)) {
            sprite.startAnimation(Animations::Run, ecs, tiles);
        }

        else if (actionState.hasNoAction()) {
            sprite.startAnimation(Animations::Idle, ecs, tiles);
        }

        else if (actionState.isInAction(Action::attack)) {
            sprite.startAnimation(Animations::Attack, ecs, tiles);
        }

        else if (actionState.isInAction(Action::spell)) {
            sprite.startAnimation(Animations::Spell, ecs, tiles);
        }

        sprite.update(dt, ecs, tiles);
    }
}
