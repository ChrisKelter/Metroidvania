//
// Created by Oskar Neuhuber on 19.01.23.
//

#pragma once

#include "../Serializer.h"
#include "../ecs/ECS.h"
#include <functional>
#include <string>
#include <toml/value.hpp>

struct Persistable {
    std::string iid;
    std::function<toml::table ()> createSaveData;
    std::function<void(const toml::table& saveData)> applySaveData;

    template <Serializable... T>
    static Persistable create(const std::string &iid, ecs::ECS &ecs, ecs::EntityId entityId)
    {
        Persistable persistable;
        persistable.iid = iid;

        persistable.applySaveData = [&ecs, iid, entityId](const toml::table &saveData) {
            ((((Serializer<T>::apply(ecs.getComponent<T>(entityId), saveData.at(Serializer<T>::key()))))), ...);
        };

        persistable.createSaveData = [&ecs, iid, entityId]() {
            toml::table saveData;
            ((((saveData[Serializer<T>::key()] = Serializer<T>::create(ecs.getComponent<T>(entityId))))), ...);
            return saveData;
        };

        return persistable;
    }
};

