//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "RenderSystem.h"
void RenderSystem::update(sf::RenderWindow &window, ecs::EntityId player)
{
    for (auto entity : fiEntities) {
        if (entity != player) {
            const auto drawable = getComponent<Drawable>(entity);
            // TODO: maybe add check if drawable is inside view because SFML does not check it
            window.draw(*drawable);
        }
    }
    const auto drawable = getComponent<Drawable>(player);
    window.draw(*drawable);
}
