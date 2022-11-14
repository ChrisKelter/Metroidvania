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
    void update();
  private:
    void handleGroundCollision(const Collider& groundCollider, const Collider& playerCollider, Gravity &playerGravity, Velocity &playerVelocity);
    CollisionLocation localizeCollision(const Collider& a, const Collider& b, float offset);
    /*bool isLeftCollision(const Collider& a, const Collider& b);
    bool isRightCollision(const Collider& a, const Collider& b);
    bool isBottomCollision(const Collider& a, const Collider& b);*/
};

#endif // CPP_METROIDVANIA_COLLISIONSYSTEM_H
