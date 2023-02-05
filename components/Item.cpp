//
// Created by chris on 05.02.2023.
//

#include "Item.h"
#include <iostream>

bool Key::canUnlockDoor(const std::string &iid)
{
    return doorIid == iid;
}

bool Items::anyItemCanUnlockDoor(const std::string& iid) {
    return std::any_of(items.cbegin(), items.cend(), [&iid](const std::shared_ptr<Item>& item){
        return item->canUnlockDoor(iid);
    });
}

void Items::addItem(const std::shared_ptr<Item>& item)
{
    items.push_back(item);
}