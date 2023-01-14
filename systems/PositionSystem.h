//
// Created by Oskar Neuhuber on 26.10.22.
//

#pragma once
#include "../components/components.h"
#include "../ecs/ECS.h"
#include <SFML/System/Time.hpp>
class PositionSystem : public ecs::System {
  public:
    void update(const ecs::ECS &ecs, sf::Time dt, const std::vector<ecs::EntityId>& tiles, ecs::EntityId playerId);
  private:
    void handleCollision(const Collider& playerCollider, const std::vector<ecs::EntityId>& tiles, sf::Vector2f &deltaPosition, sf::Vector2f &deltaPositionCorrection);
    static float calculateNewDeltaYPosition(const Collider& tileCollider, const Collider& playerCollider, float delta, float deltaCorrection);
    static float calculateNewDeltaXPosition(const Collider& tileCollider, const Collider& playerCollider, float delta, float deltaCorrection);
};
