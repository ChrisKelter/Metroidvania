//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "RenderSystem.h"
void RenderSystem::update(sf::RenderWindow &window)
{
    window.clear();
    for (auto entity : fiEntities) {
        const auto drawable = getComponent<Drawable>(entity);
        const auto position = getComponent<Position>(entity);
        //auto pos = position->getPosition();
        //auto windowSize = window.getView().;
        /*if (pos.x >= 0 && pos.x <= windowSize.x && pos.y >= 0 && pos.y <= windowSize.y) {
            window.draw(*drawable); // TODO: maybe remove if
        }*/
        window.draw(*drawable);
    }
    window.display();
}
