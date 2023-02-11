//
// Created by Oskar Neuhuber on 19.01.23.
//

#include "PersistenceSystem.h"
#include "../components/Persistable.h"


void PersistenceSystem::load(ecs::ECS &ecs, const SaveSlot slot)
{
    const auto saveGame = readSaveData(slot);

    for (const auto entity : entities) {
        const auto persistable = ecs.getComponent<Persistable>(entity);
        try {
            const auto loadedSaveData = toml::find<toml::table>(saveGame, persistable.iid);
            persistable.applySaveData(loadedSaveData);
        } catch (const std::exception &e) {
            std::cerr << "Could not load save data for " << persistable.iid << " " << e.what() << std::endl;
        }
    }

    std::cout << "Applied savegame from " << filenames.at(slot) << std::endl;
}

void PersistenceSystem::save(const ecs::ECS &ecs, const SaveSlot slot)
{
    // use temp as base, so data of unloaded levels, and dead entities are not lost
    auto saveData = readSaveData(SaveSlot::temp);

    if (slot != SaveSlot::temp) {
        auto slotTable = readSaveData(slot).as_table();
        for (const auto &[key, value] : slotTable) {
            saveData[key] = value;
        }
    }

    for (const auto entity : entities) {
        const auto persistable = ecs.getComponent<Persistable>(entity);
        const auto &data = persistable.createSaveData();
//        std::cout <<"vv" << toml::value(data) <<  "^^" << std::endl<< std::endl;
        saveData[persistable.iid] = data;
    }

    writeSaveData(slot, saveData);

    if (slot != SaveSlot::temp) {
        writeSaveData(SaveSlot::temp, saveData);
    }
}

void PersistenceSystem::writeSaveData(const SaveSlot &slot, const SaveData &saveData) const
{
    try {
        std::ofstream file(filenames.at(slot));
        file << toml::value(saveData);
        file.close();
    } catch (const std::exception &e) {
        std::cout << "Could not save game " << e.what() << std::endl;
    }
}

void PersistenceSystem::setLevel(const int level, SaveSlot slot)
{
    setValue(slot, "level", level);
}

std::optional<int> PersistenceSystem::getLevel(const SaveSlot slot) const
{
    return getValue<int>(slot, "level");
}

PersistenceSystem::SaveData PersistenceSystem::readSaveData(SaveSlot slot) const
{
    try {
        return toml::parse(filenames.at(slot));
    } catch (const std::exception &e) {
        std::cerr << "Could not load save file " << e.what() << std::endl;
        return toml::table{};
    }
}

void PersistenceSystem::saveEntity(ecs::ECS &ecs, const ecs::EntityId entity)
{
    if (!ecs.hasComponent<Persistable>(entity))
        return;
    const auto persistable = ecs.getComponent<Persistable>(entity);
    auto saveFile = readSaveData(SaveSlot::temp);
    saveFile[persistable.iid] = persistable.createSaveData();
    writeSaveData(SaveSlot::temp, saveFile);
}

void PersistenceSystem::clear(SaveSlot slot) {

    const SaveData &empty = toml::table{};
    writeSaveData(SaveSlot::temp, empty);
    writeSaveData(slot, empty);
}

void PersistenceSystem::addSkippedInstance(SaveSlot slot, const std::string& instanceId) {
    auto skippedInstances = getValue<toml::array>(slot, "skippedInstances").value_or(toml::array{});
    skippedInstances.emplace_back(instanceId);
    setValue(slot, "skippedInstances", skippedInstances);
}

std::unordered_set<std::string> PersistenceSystem::getSkippedInstances(SaveSlot slot) const
{
    auto skippedInstances = getValue<toml::array>(slot, "skippedInstances").value_or(toml::array{});
    std::unordered_set<std::string> result;

    for (const auto& instanceId : skippedInstances) {
        result.emplace(instanceId.as_string());
    }
    return result;
}

template <typename T>
std::optional<T> PersistenceSystem::getValue(SaveSlot slot, const std::string &key) const
{
    try {
        return std::optional{toml::find<T>(readSaveData(slot), key)};
    } catch (const std::exception &e) {
        std::cerr << "Could not load " << key << "!" << e.what() << std::endl;
        return std::nullopt;
    }
}

template <typename T>
void PersistenceSystem::setValue(SaveSlot slot, const std::string &key, T value)
{
    auto saveData = readSaveData(slot);
    saveData[key] = value;
    writeSaveData(slot, saveData);
}
