//
// Created by Oskar Neuhuber on 26.10.22.
//

#pragma once
#include "../components/components.h"
#include "../ecs/ECS.h"
#include <SFML/System/Time.hpp>
class PositionSystem : public ecs::System {
  public:
    void update(sf::Time dt);
    void update2(sf::Time dt, std::vector<unsigned long> tiles, sf::RenderWindow &window);
  private:
    void handleCollision(const Collider& playerCollider, const std::vector<unsigned long>& tiles, sf::Vector2f &deltaPosition);
    void moveCamera(sf::RenderWindow &window, sf::Vector2f deltaPosition);
};
