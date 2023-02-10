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

class Item {
  public:
    std::string entityIid;
    bool pickedUp = false;
    explicit Item(std::string entityIid) : entityIid(std::move(entityIid)) {}
    virtual ~Item() = default;
    virtual bool canUnlockDoor(const std::string &iid) = 0;
};

class Key : public Item {
  public:
    explicit Key(std::string entityIid, std::string doorIid) : Item(std::move(entityIid)), doorIid(std::move(doorIid))
    {
    }
    bool canUnlockDoor(const std::string &iid) override;
    std::string doorIid;
};

class Inventory {
  public:
    std::vector<std::unique_ptr<Item>> items{};
    void addItem(std::unique_ptr<Item> item);
    bool anyItemCanUnlockDoor(const std::string &iid);
};

template <>
struct serializable<Key> {
    static std::string key() { return "key"; }
    static void apply(Key &p, const toml::value &value)
    {
        p.entityIid = value.at("entityIid").as_string();
        p.doorIid = value.at("doorIid").as_string();
        p.pickedUp = value.at("pickedUp").as_boolean();
    }

    static toml::value create(const Key &p)
    {
        auto table = toml::table{};
        table["doorIid"] = p.doorIid;
        table["entityIid"] = p.entityIid;
        table["pickedUp"] = p.pickedUp;
        return table;
    }
};

template <>
struct serializable<Inventory> {
    static std::string key() { return "inventory"; }
    static void apply(Inventory &p, const toml::value &value)
    {
        const auto &array = value.as_array();

        for (const auto &item : array) {
            auto type = item.at("type").as_string();
            if (type == serializable<Key>::key()) {
                auto key = Key("", "");
                serializable<Key>::apply(key, item);
                p.addItem(std::make_unique<Key>(key));
            } else {
                std::cerr << "Unknown item type: " << type << std::endl;
            }
        }
    }

    static toml::value create(const Inventory &p)
    {
        auto array = toml::array{};
        printf("Inventory size: %zu\n", p.items.size());
        for (const auto &item : p.items) {
            auto key = dynamic_cast<Key *>(item.get());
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
