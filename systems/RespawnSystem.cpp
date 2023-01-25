//
// Created by Oskar Neuhuber on 04.12.22.
//

#include "RespawnSystem.h"
#include "../components/components.h"
#include "PersistenceSystem.h"

void RespawnSystem::update(ecs::ECS &ecs, Game& game)
{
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
            ecs.getSystem<PersistenceSystem>().saveEntity(ecs, entity);
            game.removeEnemy(entity);
            // game needs to know which elements are exist ecs.deleteEntity(entity);
        } else {
            auto &health = getComponent<Health>(entity);
            health.current = health.max;
            auto &position = getComponent<Position>(entity);
            position->setPosition(respawnPoint);
            if(entity == player) {
                auto &cameraPosition = ecs.getComponent<CameraPosition>(entity);
                cameraPosition->setPosition(respawnPoint);
            }
            std::cout << "Entity " << entity << " dead and respawned" << std::endl;
        }
    }
}
