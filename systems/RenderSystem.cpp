//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "RenderSystem.h"
void RenderSystem::update(sf::RenderWindow &window)
{
    window.clear();
    for (auto entity : fiEntities) {
        const auto drawable = getComponent<Drawable>(entity);
        // TODO: maybe add check if drawable is inside view because SFML does not check it
        window.draw(*drawable);
    }
    window.display();
}
