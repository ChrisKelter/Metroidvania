//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "BounceSystem.h"
void BounceSystem::Update()
{
    for (auto const &entity : entities) {
        auto &transformable = getComponent<Position>(entity).transformable;
        auto position = transformable->getPosition();
        auto &velocity = getComponent<Velocity>(entity);
        auto collider = getComponent<Collider>(entity).sfShape;

        const sf::FloatRect &entityBounds = collider->getGlobalBounds();

        bool bounced = false;
        if (entityBounds.top + entityBounds.height > bounds.top + bounds.height) {
            velocity.y = -velocity.y * damping;
            position.y = bounds.top + bounds.height - entityBounds.height;
            bounced = true;
        }

        if (entityBounds.top < bounds.top) {
            velocity.y = -velocity.y * damping;
            position.y = bounds.top;
            bounced = true;
        }

        if (entityBounds.left < bounds.left) {
            velocity.x = -velocity.x * damping;
            position.x = bounds.left;
            bounced = true;
        }

        if (entityBounds.left + entityBounds.width > bounds.left + bounds.width) {
            velocity.x = -velocity.x * damping;
            position.x = bounds.left + bounds.width - entityBounds.width;
            bounced = true;
        }

        if (bounced) {
            sf::Sound sound;
            sound.setMinDistance(std::max(bounds.width, bounds.height));
            sound.setBuffer(buffer);
            sound.setPosition(position.x, position.y, 0);
            sound.play();
        }
        transformable->setPosition(position);
    }
}
