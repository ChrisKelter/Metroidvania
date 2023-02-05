//
// Created by chris on 05.02.2023.
//

#include "Item.h"

bool Items::hasKeyForDoor(const std::string& iid) {
    return std::any_of(items.cbegin(), items.cend(), [&iid](Item item){
        // item is type of key
        if (Key* key = dynamic_cast<Key*>(&item)) {
            return key->getDoorIid() == iid;    // key door iid is equal to request iid
        }
        return false;
    });
}