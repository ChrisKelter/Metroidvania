//
// Created by chris on 27.11.2022.
//

#ifndef CPP_METROIDVANIA_PHYSICSSYSTEM_H
#define CPP_METROIDVANIA_PHYSICSSYSTEM_H

#include "../components/ActionState.h"
#include "../components/components.h"
#include "../ecs/ECS.h"
#include <SFML/System/Time.hpp>
#include <algorithm>

class PhysicsSystem : public ecs::System {
  public:
    void update(sf::Time dt);
};

#endif // CPP_METROIDVANIA_PHYSICSSYSTEM_H
