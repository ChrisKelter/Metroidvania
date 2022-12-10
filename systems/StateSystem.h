//
// Created by Oskar Neuhuber on 12.11.22.
//

#pragma once

#include "../components/components.h"
#include "../ecs/ECS.h"
#include "../statemachine/StateMachine.h"

class StateSystem : public ecs::System {
    public:
      void update(const sf::Time dt, const ecs::ECS &ecs);

};
