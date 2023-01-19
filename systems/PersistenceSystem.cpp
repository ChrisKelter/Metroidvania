//
// Created by Oskar Neuhuber on 19.01.23.
//

#include "PersistenceSystem.h"
#include "../components/Persistable.h"
#include <toml.hpp>

void PersistenceSystem::load(ecs::ECS &ecs)
{
    const auto saveGame = toml::parse(filename);

    for (const auto entity : entities) {
        const auto persistable = ecs.getComponent<Persistable>(entity);
        find(saveGame, persistable.iid);
        toml::table loadedSaveData = toml::find<toml::table>(saveGame, persistable.iid);
        persistable.applySaveData(loadedSaveData);
    }

    std::cout << "Loaded savegame from " << filename << std::endl;
}

void PersistenceSystem::save(const ecs::ECS &ecs) {
    toml::table saveFile;
    for (const auto entity : entities){
        const auto persistable = ecs.getComponent<Persistable>(entity);
        saveFile[persistable.iid] = persistable.createSaveData();
    }
    std::ofstream file(filename);
    file << toml::value(saveFile);
    file.close();
    std::cout << "Saved game to " << filename << std::endl;
}
