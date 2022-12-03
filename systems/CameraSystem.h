//
// Created by chris on 01.12.2022.
//

#ifndef CPP_METROIDVANIA_CAMERASYSTEM_H
#define CPP_METROIDVANIA_CAMERASYSTEM_H

#include "../components/components.h"
#include "../ecs/ECS.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>

class CameraSystem : public ecs::System {
  public:
    void update(ecs::EntityId player, sf::Vector2i globalBound, sf::RenderWindow &window);
  private:
    sf::Vector2f toCenterCords(sf::Vector2f cord, sf::Vector2f globalCord);
    sf::Vector2f minGlobalCords(sf::Vector2f viewCord);
    sf::Vector2f maxGlobalCords(sf::Vector2f viewCord, sf::Vector2f globalCords);
};

#endif // CPP_METROIDVANIA_CAMERASYSTEM_H
