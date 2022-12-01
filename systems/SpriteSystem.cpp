//
// Created by Oskar Neuhuber on 30.10.22.
//

#include "SpriteSystem.h"
void SpriteSystem::update(sf::Time dt)
{
    for (auto entity : entities) {
        auto &sprite = getComponent<AnimatedSprite>(entity);
        auto action = getComponent<Action>(entity);
        if (action == Action::moveLeft || action == Action::moveRight) {
            sprite.startAnimation(Animations::Walk);
        }

        else if (action == Action::run) {
            sprite.startAnimation(Animations::Run);
        } else if (action == Action::none) {
            sprite.startAnimation(Animations::Idle);
        } else if (action == Action::attack) {
            sprite.startAnimation(Animations::Attack);
        }
        sprite.update(dt);
    }
}
