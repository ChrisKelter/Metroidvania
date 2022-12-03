//
// Created by chris on 01.12.2022.
//

#include "CameraSystem.h"
void CameraSystem::update(ecs::EntityId playerId, sf::Vector2i globalBounds, sf::RenderWindow &window) {
    sf::View view = window.getDefaultView();
    auto collider = getComponent<Collider>(playerId);
    auto playerBounds = collider->getGlobalBounds();
    auto viewSize = view.getSize();

    sf::Vector2f playerCenter{playerBounds.left + playerBounds.width / 2, playerBounds.top + playerBounds.height / 2};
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

    /*auto minGlobCords = minGlobalCords(viewSize);
    auto maxGlobCords = maxGlobalCords(viewSize, static_cast<sf::Vector2f>(globalBounds));
    newCenter.x = std::max(playerCenter.x, minGlobCords.x);
    newCenter.x = std::min(playerCenter.x, maxGlobCords.x);

    newCenter.y = std::max(playerCenter.y, minGlobCords.y);
    newCenter.y = std::min(playerCenter.y, maxGlobCords.y);*/

    //view.setCenter(toCenterCords(newCenter, static_cast<sf::Vector2f>(globalBounds)));
    view.setCenter(newCenter);
    window.setView(view);
}
sf::Vector2f CameraSystem::toCenterCords(sf::Vector2f cord, sf::Vector2f globalCord)
{
    cord.x -= globalCord.x / 2;
    cord.y -= globalCord.y / 2;
    return cord;
}
sf::Vector2f CameraSystem::minGlobalCords(sf::Vector2f viewCord)
{
    viewCord.x /= 2;
    viewCord.y /= 2;
    return viewCord;
}
sf::Vector2f CameraSystem::maxGlobalCords(sf::Vector2f viewCord, sf::Vector2f globalCords)
{
    return sf::Vector2f{globalCords.x - viewCord.x /2, globalCords.y - viewCord.y / 2};
}
