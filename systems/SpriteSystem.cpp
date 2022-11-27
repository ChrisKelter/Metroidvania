//
// Created by Oskar Neuhuber on 30.10.22.
//

#include "SpriteSystem.h"
void SpriteSystem::update(sf::Time dt)
{
    for (auto entity : entities) {
        auto &sprite = getComponent<AnimatedSprite>(entity);
        /*sprite.totalTime += dt;
        if (sprite.totalTime >= sprite.switchTime) {
            sprite.totalTime -= sprite.switchTime;
            sprite.frame++;
            if (sprite.frame >= sprite.frames) {
                sprite.frame = 0;
            }
            auto xPos = sprite.frame * sprite.shapeSize.x + sprite.frame * sprite.spaceBetween;
            auto yPos = sprite.height - sprite.shapeSize.y;
            const auto rect = sf::IntRect(xPos + sprite.textureOffset.x, yPos + sprite.textureOffset.y, sprite.shapeSize.x, sprite.shapeSize.y
                                          );
            sprite.sprite->setTextureRect(rect);
        }*/

        sprite.update(dt);
    }
}
