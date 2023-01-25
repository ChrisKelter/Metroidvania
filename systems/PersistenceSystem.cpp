//
// Created by Oskar Neuhuber on 19.01.23.
//

#include "PersistenceSystem.h"
#include "../components/Persistable.h"
#include <toml.hpp>

void PersistenceSystem::load(ecs::ECS &ecs, const SaveSlot slot)
{
    if (slot == SaveSlot::temp)
        std::cout << "load temp" << std::endl;
    else
        std::cout << "load slot" << std::endl;

    const auto saveGame = loadSaveData(slot);

    for (const auto entity : entities) {
        const auto persistable = ecs.getComponent<Persistable>(entity);
        try {
            const auto loadedSaveData = toml::find<toml::table>(saveGame, persistable.iid);
            persistable.applySaveData(loadedSaveData);
        } catch (const std::exception &e) {
            std::cout << "Could not load save data for " << persistable.iid << " " << e.what() << std::endl;
        }
    }

    std::cout << "Applied savegame from " << filenames.at(slot) << std::endl;
}

void PersistenceSystem::save(const ecs::ECS &ecs, const SaveSlot slot)
{
    // use temp as base, so data of unloaded levels, and dead entities are not lost
    auto saveFile = loadSaveData(SaveSlot::temp);

    if (slot != SaveSlot::temp) {
        auto slotTable = loadSaveData(slot).as_table();
        for (const auto &[key, value] : slotTable) {
            saveFile[key] = value;
        }
    }

    for (const auto entity : entities) {
        const auto persistable = ecs.getComponent<Persistable>(entity);
        saveFile[persistable.iid] = persistable.createSaveData();
    }
    try {
        std::ofstream tempFile(filenames.at(SaveSlot::temp));
        tempFile << toml::value(saveFile);
        tempFile.close();
        if(slot != SaveSlot::temp){
            std::ofstream file(filenames.at(slot));
            file << toml::value(saveFile);
            file.close();
        }
        std::cout << "Saved game to " << filenames.at(slot) << std::endl;
    } catch (const std::exception &e) {
        std::cout << "Could not save game " << e.what() << std::endl;
    }
}

void PersistenceSystem::setLevel(const int level)
{
    SaveSlot slot = SaveSlot::slot1;
    auto saveFile = loadSaveData(slot);
    saveFile["level"] = level;
    try {
        std::ofstream file(filenames.at(slot));
        file << toml::value(saveFile);
        file.close();
        std::cout << "Saved level to " << filenames.at(slot) << std::endl;
    } catch (const std::exception &e) {
        std::cout << "Could not save level " << e.what() << std::endl;
    }
}

toml::basic_value<toml::discard_comments> PersistenceSystem::loadSaveData(const SaveSlot slot) const
{
    try {
        return toml::parse(filenames.at(slot));
    } catch (const std::exception &e) {
        std::cout << "Could not load save file " << e.what() << std::endl;
        return toml::table{};
    }
}
int PersistenceSystem::getLevel(SaveSlot slot) const
{
    assert(slot != SaveSlot::temp);
    try {
        return toml::find<int>(loadSaveData(slot), "level");
    } catch (const std::exception &e) {
        std::cout << "Could not load level number! " << e.what() << std::endl;
        return 0;
    }
}
void PersistenceSystem::saveEntity(ecs::ECS &ecs, const ecs::EntityId entity) {
    if(!ecs.hasComponent<Persistable>(entity))
        return ;
    const auto persistable = ecs.getComponent<Persistable>(entity);
    auto saveFile = loadSaveData(SaveSlot::temp);
    saveFile[persistable.iid] = persistable.createSaveData();
    try {
        std::ofstream tempFile(filenames.at(SaveSlot::temp));
        tempFile << toml::value(saveFile);
        tempFile.close();
        std::cout << "Saved entity to " << filenames.at(SaveSlot::temp) << std::endl;
    } catch (const std::exception &e) {
        std::cout << "Could not save entity " << e.what() << std::endl;
    }
}
