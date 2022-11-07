//
// Created by Oskar Neuhuber on 30.10.22.
//

#include "SpriteSystem.h"
void SpriteSystem::update(sf::Time dt)
{
    for (auto entity : entities) {
        auto &sprite = getComponent<AnimatedSprite>(entity);
        sprite.totalTime += dt;
        if (sprite.totalTime >= sprite.switchTime) {
            sprite.totalTime -= sprite.switchTime;
            sprite.frame++;
            if (sprite.frame >= sprite.frames) {
                sprite.frame = 0;
            }
            const auto rect = sf::IntRect(sprite.frame * sprite.width, 0, sprite.width, sprite.height);
            sprite.sprite->setTextureRect(rect);
        }
    }
}
