//
// Created by chris on 05.02.2023.
//

#include "Item.h"
#include <iostream>

bool Key::canUnlockDoor(const std::string &iid)
{
    return doorIid == iid;
}

bool Inventory::canUnlockDoor(const std::string &iid) const
{
    return std::any_of(items.cbegin(), items.cend(), [&iid](const auto &item) {
        Key *key = dynamic_cast<Key *>(item.get());
        return key != nullptr && key->canUnlockDoor(iid);
    });
}
