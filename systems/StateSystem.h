//
// Created by Oskar Neuhuber on 12.11.22.
//

#pragma once

#include "../components/components.h"
#include "../ecs/ECS.h"
#include "../statemachine/StateMachine.h"

class StateSystem : public ecs::System {
    ecs::ECS *ecs;

  public:
    void update(sf::Time dt);
    void setEcs(ecs::ECS *system){this->ecs = system;}

    template <class T>
    T &findComponent( ecs::EntityId id) const
    {
        return ecs->getComponent<T>(id);
    }
};
