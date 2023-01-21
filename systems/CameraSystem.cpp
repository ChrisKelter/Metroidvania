//
// Created by chris on 01.12.2022.
//

#include "CameraSystem.h"
void CameraSystem::update(ecs::EntityId playerId, sf::Vector2i globalBounds, sf::RenderWindow &window) {
    sf::View view = window.getDefaultView();
    auto collider = getComponent<Collider>(playerId);
    auto cameraPosition = getComponent<CameraPosition>(playerId);
    //auto playerBounds = collider->getGlobalBounds();
    auto viewSize = view.getSize();

    //sf::Vector2f playerCenter{playerBounds.left + playerBounds.width / 2, playerBounds.top + playerBounds.height / 2};
    sf::Vector2f playerCenter{ cameraPosition->getPosition().x +  16.0f / 2, cameraPosition->getPosition().y + 16.0f / 2};
    sf::Vector2f newCenter{};


    if (playerCenter.x - viewSize.x / 2 < 0) {
        newCenter.x = viewSize.x / 2;
    }

    else if (playerCenter.x + viewSize.x / 2 > (float)globalBounds.x) {
        newCenter.x = (float)globalBounds.x - viewSize.x / 2;
    }

    else {
        newCenter.x = playerCenter.x;
    }

    if (playerCenter.y - viewSize.y / 2 < 0) {
        newCenter.y = viewSize.y / 2;
    }

    else if (playerCenter.y + viewSize.y / 2 > (float )globalBounds.y) {
        newCenter.y = (float )globalBounds.y - viewSize.y / 2;
    }

    else {
        newCenter.y = playerCenter.y;
    }

    newCenter.x = std::max(newCenter.x, (float )window.getSize().x / 2);
    newCenter.y = std::max(newCenter.y, (float )window.getSize().y / 2);

    view.setCenter(newCenter);
    window.setView(view);
}
