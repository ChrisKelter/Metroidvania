//
// Created by chris on 05.02.2023.
//

#pragma once
#include <string>
#include <vector>
#include <algorithm>

class Item {
  public:
    virtual ~Item() = default;
};

class Key : public Item {
  public:
    Key(std::string iid) : doorIid(iid) {}
    std::string getDoorIid() {return doorIid; }
  private:
    std::string doorIid;
};

class Items {
  private:
    std::vector<Item> items;
  public:
    bool hasKeyForDoor(const std::string& iid);
};
