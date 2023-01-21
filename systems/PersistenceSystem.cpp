//
// Created by Oskar Neuhuber on 19.01.23.
//

#include "PersistenceSystem.h"
#include "../components/Persistable.h"
#include <toml.hpp>

void PersistenceSystem::load(ecs::ECS &ecs)
{
    const auto saveGame = loadSaveData();

    for (const auto entity : entities) {
        const auto persistable = ecs.getComponent<Persistable>(entity);
        try {
            const auto loadedSaveData = toml::find<toml::table>(saveGame, persistable.iid);
            persistable.applySaveData(loadedSaveData);
        } catch (const std::exception &e) {
            std::cout << "Could not load save data for " << persistable.iid << " " << e.what() << std::endl;
        }
    }

    std::cout << "Loaded savegame from " << filename << std::endl;
}

toml::basic_value<toml::discard_comments> PersistenceSystem::loadSaveData() const
{
    try {
        return toml::parse(filename);
    } catch (const std::exception &e) {
        std::cout << "Could not load save file " << e.what() << std::endl;
        return toml::table{};
    }
}

void PersistenceSystem::save(const ecs::ECS &ecs)
{
    toml::table saveFile;
    for (const auto entity : entities) {
        const auto persistable = ecs.getComponent<Persistable>(entity);
        saveFile[persistable.iid] = persistable.createSaveData();
    }
    try{
        std::ofstream file(filename);
        file << toml::value(saveFile);
        file.close();
        std::cout << "Saved game to " << filename << std::endl;
    }
    catch (const std::exception &e) {
        std::cout << "Could not save game " << e.what() << std::endl;
    }
}
