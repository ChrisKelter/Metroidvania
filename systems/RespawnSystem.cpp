//
// Created by Oskar Neuhuber on 04.12.22.
//

#include "RespawnSystem.h"
#include "PersistenceSystem.h"

void RespawnSystem::update(ecs::ECS &ecs, Game& game)
{
    auto &currentState = ecs.getComponent<CurrentState>(game.getMenu()); 
    auto player = game.getPlayer();
    std::vector<ecs::EntityId> dead;
    std::copy_if (entities.begin(), entities.end(), std::back_inserter(dead), [&ecs ](ecs::EntityId e){
        const auto &health = ecs.getComponent<Health>(e);
        return health.current <= 0;
    } );

    for (auto entity : dead) {
        const auto &respawnPoint = getComponent<RespawnPoint>(entity);
        if(respawnPoint == noRespawn) {
            std::cout << "Entity " << entity << " dead and deleted" << std::endl;
            game.removePersistently(entity);
        } else {
            auto &health = getComponent<Health>(entity);
            health.current = health.max;
            auto &position = getComponent<Position>(entity);
            position->setPosition(respawnPoint);
            if(entity == player) {
                currentState = CurrentState::playerDead;
                auto &cameraPosition = ecs.getComponent<CameraPosition>(entity);
                cameraPosition->setPosition(respawnPoint);
            }
            std::cout << "Entity " << entity << " dead and respawned" << std::endl;
        }
    }
}
