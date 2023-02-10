//
// Created by chris on 05.02.2023.
//

#include "Item.h"
#include <iostream>

bool Key::canUnlockDoor(const std::string &iid)
{
    return doorIid == iid;
}

bool Inventory::anyItemCanUnlockDoor(const std::string& iid) {
    return std::any_of(items.cbegin(), items.cend(), [&iid](const auto& item){
        return item->canUnlockDoor(iid);
    });
}

void Inventory::addItem(std::unique_ptr<Item> item)
{
    bool alreadyCollected = std::any_of(items.begin(), items.end(), [&item](const auto& i){
        return i->entityIid == item->entityIid;
    });
    if(alreadyCollected) {
        std::cout << "Item already collected" << std::endl;
        return;
    }
    items.push_back(std::move(item));
}
