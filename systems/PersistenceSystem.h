//
// Created by Oskar Neuhuber on 19.01.23.
//

#pragma once

#include "../ecs/ECS.h"
#include <fstream>
#include <optional>
#include <toml.hpp>

enum class SaveSlot { temp, slot1, slot2, slot3 };

class PersistenceSystem : public ecs::System {
  public:
    void save(const ecs::ECS &ecs, SaveSlot slot);
    void load(ecs::ECS &ecs, SaveSlot slot);
    void setLevel(int level, SaveSlot slot);
    std::optional<int> getLevel(SaveSlot slot) const;

    void addSkippedInstance(SaveSlot saveSlot, const std::string& instanceId);
    std::unordered_set<std::string> getSkippedInstances(SaveSlot slot) const;

    void saveEntity(ecs::ECS &ecs, ecs::EntityId id);

    void clear(SaveSlot slot);

  private:
    using SaveData = toml::basic_value<toml::discard_comments>;
    SaveData readSaveData(SaveSlot slot) const;
    void writeSaveData(const SaveSlot &slot, const SaveData &saveData) const;

    template <typename T>
    std::optional<T> getValue(SaveSlot slot, const std::string &key) const;

    template <typename T>
    void setValue(SaveSlot slot, const std::string &key, T value);

    const std::unordered_map<SaveSlot, std::string> filenames = {{SaveSlot::slot1, "savegame1.toml"},
                                                                 {SaveSlot::slot2, "savegame2.toml"},
                                                                 {SaveSlot::slot3, "savegame3.toml"},
                                                                 {SaveSlot::temp, "temp.toml"}};
};
