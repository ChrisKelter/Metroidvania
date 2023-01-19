//
// Created by Oskar Neuhuber on 19.01.23.
//

#pragma once

#include "../ecs/ECS.h"
#include <string>
#include <toml/value.hpp>
#include "../serializable.h"
#include <functional>

struct Persistable {
    std::string iid;
    std::function<toml::table ()> createSaveData;
    std::function<void(const toml::table& saveData)> applySaveData;

    template <typename... T>
    static Persistable create(const std::string &iid, ecs::ECS &ecs, ecs::EntityId entityId)
    {
        Persistable persistable;
        persistable.iid = iid;

        persistable.applySaveData = [&ecs, iid, entityId](const toml::table &saveData) {
            ((((serializable<T>{}.apply(ecs.getComponent<T>(entityId), saveData.at(serializable<T>{}.key()))))), ...);
        };

        persistable.createSaveData = [&ecs, iid, entityId]() {
            toml::table saveData;
            ((((saveData[serializable<T>{}.key()] = serializable<T>{}.create(ecs.getComponent<T>(entityId))))), ...);
            return saveData;
        };

        return persistable;
    }
};

