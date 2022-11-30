//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "RenderSystem.h"
void RenderSystem::update(sf::RenderWindow &window)
{
    //window.clear(); // KM: removed this to get tilemap to run 
    for (auto entity : fiEntities) {
        const auto drawable = getComponent<Drawable>(entity);
        window.draw(*drawable);
    }
    window.display();
}
