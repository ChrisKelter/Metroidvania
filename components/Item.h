//
// Created by chris on 05.02.2023.
//

#pragma once
#include <string>
#include <utility>
#include <vector>
#include <algorithm>
#include <memory>
#include <typeinfo>

class Item {
  private:
    std::string entityIid;
  public:
    explicit Item(std::string entityIid) : entityIid(std::move(entityIid)) {}
    virtual ~Item() = default;
    virtual bool canUnlockDoor(const std::string& iid)= 0;
    std::string getEntityIid() { return entityIid; }
};

class Key : public Item {
  public:
    explicit Key(std::string entityIid, std::string doorIid) : Item(std::move(entityIid)), doorIid(std::move(doorIid)) {}
    bool canUnlockDoor(const std::string& iid) override;
  private:
    std::string doorIid;
};

class Inventory {
  private:
    std::vector<std::shared_ptr<Item>> items{};
  public:
    void addItem(const std::shared_ptr<Item>& item);
    bool anyItemCanUnlockDoor(const std::string& iid);
};
