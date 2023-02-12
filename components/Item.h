//
// Created by chris on 05.02.2023.
//

#pragma once
#include "../serializable.h"
#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <typeinfo>
#include <utility>
#include <vector>

struct Item {
    std::string entityName;
    Item(std::string entityName) : entityName(std::move(entityName)) {}
    virtual ~Item() = default;
};

struct Key : public Item {
  public:
    std::string doorIid;
    explicit Key(std::string entityName, std::string doorIid) : Item(std::move(entityName)), doorIid(std::move(doorIid)) {
    }
    bool canUnlockDoor(const std::string &iid);
};

struct Heart : public Item {
    Heart(std::string entityName) : Item(std::move(entityName)) {}
    float health = 20; //
};

struct JumpItem : public Item {
    JumpItem(std::string entityName) : Item(std::move(entityName)) {}
};

class Inventory {
public:
    std::vector<std::unique_ptr<Item>> items{};
    bool canUnlockDoor(const std::string &iid) const;
};

template <>
struct serializable<Key> {
    static std::string key() { return "key"; }
    static void apply(Key &key, const toml::value &value)
    {
        key.doorIid = value.at("doorIid").as_string();
        key.entityName = value.at("entityName").as_string();
    }

    static toml::value create(const Key &p)
    {
        auto table = toml::table{};
        table["doorIid"] = p.doorIid;
        table["entityName"] = p.entityName;
        return table;
    }
};

template <>
struct serializable<Heart> {
    static std::string key() { return "heart"; }
    static void apply(Heart &heart, const toml::value &value)
    {
        heart.entityName = value.at("entityName").as_string();
        heart.health = value.at("health").as_floating();    // TODO: @Oskar: SerializationUtil::asFloat(value.at("health"))
    }

    static toml::value create(const Heart &p)
    {
        auto table = toml::table{};
        table["entityName"] = p.entityName;
        table["health"] = p.health;
        return table;
    }
};

template <>
struct serializable<JumpItem> {
    static std::string key() { return "double_jump"; }
    static void apply(JumpItem &jump, const toml::value &value)
    {
        jump.entityName = value.at("entityName").as_string();
    }

    static toml::value create(const JumpItem &p)
    {
        auto table = toml::table{};
        table["entityName"] = p.entityName;
        return table;
    }
};

template <>
struct serializable<Inventory> {
    static std::string key() { return "inventory"; }
    static void apply(Inventory &inventory, const toml::value &value)
    {
        const auto &array = value.as_array();
        inventory.items.clear();

        for (const auto &item : array) {
            auto type = item.at("type").as_string();
            if (type == serializable<Key>::key()) {
                auto key = Key(std::string(), "");
                serializable<Key>::apply(key, item);
                inventory.items.emplace_back(std::make_unique<Key>(key));
            } else  if (type == serializable<Heart>::key()) {
                auto heart = Heart(std::string());
                serializable<Heart>::apply(heart, item);
                inventory.items.emplace_back(std::make_unique<Heart>(heart));
            } else  if (type == serializable<JumpItem>::key()) {
                auto jumpItem = JumpItem(std::string());
                serializable<JumpItem>::apply(jumpItem, item);
                inventory.items.emplace_back(std::make_unique<JumpItem>(jumpItem));
            }

            else {
                std::cerr << "Unknown item type: " << type << std::endl;
            }
        }
    }

    static toml::value create(const Inventory &p)
    {
        auto array = toml::array{};
        for (const auto &item : p.items) {
            auto key = dynamic_cast<Key*>(item.get());
            auto heart = dynamic_cast<Heart*>(item.get());
            auto jumpItem = dynamic_cast<JumpItem*>(item.get());
            if(key != nullptr) {
                auto table = serializable<Key>::create(*key);
                table["type"] = serializable<Key>::key();
                array.push_back(table);
            } else if (heart != nullptr) {
                auto table = serializable<Heart>::create(*heart);
                table["type"] = serializable<Heart>::key();
                array.push_back(table);
            } else if (jumpItem != nullptr) {
                auto table = serializable<JumpItem>::create(*jumpItem);
                table["type"] = serializable<JumpItem>::key();
                array.push_back(table);
            }


            else{
                std::cerr << "Unknown item type: " << typeid(item).name() << std::endl;
            }
        }
        return array;
    }
};
