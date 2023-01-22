//
// Created by Oskar Neuhuber on 30.10.22.
//

#include "SpriteSystem.h"
#include "../components/ActionState.h"
void SpriteSystem::update(sf::Time dt, const ecs::ECS &ecs, std::vector<ecs::EntityId> tiles)
{
    for (auto entity : entities) {
        auto &sprite = getComponent<AnimatedSprite>(entity);
        //auto action = getComponent<Action>(entity);
        auto actionState = getComponent<ActionState>(entity);

        if (actionState.inAction(Action::moveRight) || actionState.inAction(Action::moveLeft)) {
            sprite.startAnimation(Animations::Walk, ecs, tiles);
        }

        else if (actionState.inAction(Action::run)) {
            sprite.startAnimation(Animations::Run, ecs, tiles);
        }

        else if (actionState.noAction()) {
            sprite.startAnimation(Animations::Idle, ecs, tiles);
        }

        else if (actionState.inAction(Action::attack)) {
            sprite.startAnimation(Animations::Attack, ecs, tiles);
        }


        /*if (action == Action::moveLeft || action == Action::moveRight) {
            sprite.startAnimation(Animations::Walk, ecs, tiles);
        }

        else if (action == Action::run) {
            sprite.startAnimation(Animations::Run, ecs, tiles);
        } else if (action == Action::none) {
            sprite.startAnimation(Animations::Idle, ecs, tiles);
        } else if (action == Action::attack) {
            sprite.startAnimation(Animations::Attack, ecs, tiles);
        }*/
        sprite.update(dt, ecs, tiles);
    }
}
