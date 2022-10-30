//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "RenderSystem.h"
void RenderSystem::update(sf::RenderWindow &window)
{
    window.clear();
    for (auto entity : entities) {
        const auto drawable = getComponent<Drawable>(entity).drawable;
        window.draw(*drawable);
    }
    window.display();
}
