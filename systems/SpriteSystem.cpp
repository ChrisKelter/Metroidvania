//
// Created by Oskar Neuhuber on 30.10.22.
//

#include "SpriteSystem.h"
void SpriteSystem::update(sf::Time dt)
{
    for (auto entity : entities) {
        auto &sprite = getComponent<AnimatedSprite>(entity);

        sprite.update(dt);
    }
}
