//
// Created by chris on 08.11.2022.
//

#ifndef CPP_METROIDVANIA_COLLISIONSYSTEM_H
#define CPP_METROIDVANIA_COLLISIONSYSTEM_H

#include "../ecs/ECS.h"
#include "../components/components.h"
#include "../Util.h"

class CollisionSystem : public ecs::System{
  public:
    void update();
  private:
    bool handleGroundCollision(const Collider& groundCollider, const Collider& playerCollider);

};

#endif // CPP_METROIDVANIA_COLLISIONSYSTEM_H
