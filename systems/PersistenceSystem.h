//
// Created by Oskar Neuhuber on 19.01.23.
//

#pragma once

#include "../ecs/ECS.h"
#include "toml/value.hpp"
enum class SaveSlot {temp, slot1, slot2, slot3 };

class PersistenceSystem : public ecs::System {
  public:
    void save(const ecs::ECS &ecs, const SaveSlot slot);
    void load(ecs::ECS &ecs, const SaveSlot slot);
    void setLevel(int level);
    int getLevel(SaveSlot slot) const;

    void saveEntity(ecs::ECS &ecs, ecs::EntityId id);

  private:
    const std::unordered_map<SaveSlot, std::string> filenames = {{SaveSlot::slot1, "savegame1.toml"},
                                                                 {SaveSlot::slot2, "savegame2.toml"},
                                                                 {SaveSlot::slot3, "savegame3.toml"},
                                                                 {SaveSlot::temp, "temp.toml"}};
    toml::basic_value<toml::discard_comments> loadSaveData(const SaveSlot slot) const;
};
