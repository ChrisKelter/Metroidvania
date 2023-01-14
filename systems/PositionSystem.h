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
    static sf::Vector2f interpolationOfDeltaPosition(float tileSize, sf::Vector2f deltaPosition);
    static float limitDeltaPosition(float tileSize, float deltaPosition);
    void handleCollision(const Collider& playerCollider, const std::vector<ecs::EntityId>& tiles, sf::Vector2f &deltaPosition, sf::Vector2f &deltaPositionCorrection);
    static float calculateNewDeltaYPosition(const sf::FloatRect & tileCollider, const sf::FloatRect & playerCollider, float delta);
    static float calculateNewDeltaXPosition(const Collider& tileCollider, const Collider& playerCollider, float delta, float deltaCorrection);
};
