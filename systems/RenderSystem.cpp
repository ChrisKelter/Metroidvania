//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "RenderSystem.h"
void RenderSystem::update(sf::RenderWindow &window)
{
    window.clear();
    for (auto entity : entities) {
        auto &drawable = getComponent<Drawable>(entity);
        auto &position = getComponent<Position>(entity);

        drawable.sfShape->setPosition(position);
        window.draw(*drawable.sfShape);
    }
    window.display();
}
