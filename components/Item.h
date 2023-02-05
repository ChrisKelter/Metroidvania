//
// Created by chris on 05.02.2023.
//

#pragma once
#include <string>
#include <utility>
#include <vector>
#include <algorithm>
#include <memory>

class Item {
  public:
    virtual ~Item() = default;
    virtual bool canUnlockDoor(const std::string& iid) = 0; // TODO: pure virtual!? does not work, do not know why
};

class Key : public Item {
  public:
    explicit Key(std::string iid) : doorIid(std::move(iid)) {}
    bool canUnlockDoor(const std::string& iid) override;
  private:
    std::string doorIid;
};

class Items {
  private:
    std::vector<std::shared_ptr<Item>> items{};
  public:
    void addItem(const std::shared_ptr<Item>& item);
    bool anyItemCanUnlockDoor(const std::string& iid);
};
