//
// Created by chris on 08.11.2022.
//

#ifndef CPP_METROIDVANIA_COLLISIONSYSTEM_H
#define CPP_METROIDVANIA_COLLISIONSYSTEM_H

#include "../ecs/ECS.h"
#include "../components/components.h"
#include "../Util.h"

enum CollisionLocation {
    top,
    left,
    right,
    bottom,
    no
};

class CollisionSystem : public ecs::System{
  public:
    void update(sf::Time lastUpdate);
  private:
    void handleGroundCollision(const Collider& groundCollider, const Collider& playerCollider, CollisionState &collisionState, sf::Time lastUpdate);
    CollisionLocation localizeCollision(const Collider& a, const Collider& b, float offset);
};

#endif // CPP_METROIDVANIA_COLLISIONSYSTEM_H
