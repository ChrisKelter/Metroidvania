//
// Created by chris on 05.02.2023.
//

#pragma once
#include <algorithm>
#include <memory>
#include <string>
#include <typeinfo>
#include <utility>
#include <vector>
#include "../serializable.h"
#include <iostream>

struct Item {
    std::string iid;
    Item(std::string iid) : iid(std::move(iid)) {}
    virtual ~Item() = default;
};

struct Key : public Item {
  public:
    std::string doorIid;
    explicit Key(std::string iid, std::string doorIid) : Item(std::move(iid)), doorIid(std::move(doorIid)) {
    }
    bool canUnlockDoor(const std::string &iid);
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
        key.iid = value.at("iid").as_string();
    }

    static toml::value create(const Key &p)
    {
        auto table = toml::table{};
        table["doorIid"] = p.doorIid;
        table["iid"] = p.iid;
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
            } else {
                std::cerr << "Unknown item type: " << type << std::endl;
            }
        }
    }

    static toml::value create(const Inventory &p)
    {
        auto array = toml::array{};
        for (const auto &item : p.items) {
            auto key = dynamic_cast<Key*>(item.get());
            if(key != nullptr) {
                auto table = serializable<Key>::create(*key);
                table["type"] = serializable<Key>::key();
                array.push_back(table);
            }else{
                std::cerr << "Unknown item type: " << typeid(item).name() << std::endl;
            }
        }
        return array;
    }
};
