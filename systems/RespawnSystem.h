//
// Created by Oskar Neuhuber on 04.12.22.
//

#pragma once
#include "../Game.h"
#include "../ecs/ECS.h"
class RespawnSystem : public ecs::System{
public:
    void update(ecs::ECS &ecs, Game& game);
};

