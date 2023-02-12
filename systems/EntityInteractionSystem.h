//
// Created by chris on 21.01.2023.
//

#ifndef CPP_METROIDVANIA_ENTITYINTERACTIONSYSTEM_H
#define CPP_METROIDVANIA_ENTITYINTERACTIONSYSTEM_H

#include "../Game.h"
#include "../components/components.h"
#include "../ecs/ECS.h"
#include <SFML/System/Time.hpp>

class EntityInteractionSystem : public ecs::System {
  public:
    void update(sf::Time dt, Game& game, ecs::ECS &ecs);
  private:
    static void switchLevel(Game& game, ecs::ECS &ecs, Door doorLink);
};

#endif // CPP_METROIDVANIA_ENTITYINTERACTIONSYSTEM_H
