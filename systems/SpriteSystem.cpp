//
// Created by Oskar Neuhuber on 30.10.22.
//

#include "SpriteSystem.h"
void SpriteSystem::update(sf::Time dt)
{
    for (auto entity : entities) {
        auto &sprite = getComponent<AnimatedSprite>(entity);
        if(sprite.totalTime == sf::Time::Zero) { // initialize
            sprite.sprite->setTexture(sprite.texture);
            sprite.sprite->setTextureRect(sf::IntRect(0, 0, sprite.width, sprite.height));
        }
        sprite.totalTime += dt;
        if (sprite.totalTime >= sprite.switchTime) {
            sprite.totalTime -= sprite.switchTime;
            sprite.frame++;
            if (sprite.frame >= sprite.frames) {
                sprite.frame = 0;
            }
            const sf::Rect<int> rect = sf::IntRect(sprite.frame * sprite.width, 0, sprite.width, sprite.height);

            sprite.sprite->setTextureRect(rect);
        }

    }
}
