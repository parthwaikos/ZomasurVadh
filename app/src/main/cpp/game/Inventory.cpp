#include "Inventory.h"
#include "Log.h"
#include <algorithm>

namespace Game {

Inventory::Inventory() {
    initializeSlots();
}

void Inventory::initializeSlots() {
    mItems.clear();

    mItems.push_back({
        ItemType::HEALTH_PACK,
        "Health Pack",
        0,
        5,
        50,
        "Restores 50 health points"
    });

    mItems.push_back({
        ItemType::AMMO_PACK,
        "Ammo Pack",
        0,
        10,
        30,
        "Restores reserve ammo for all weapons"
    });

    mItems.push_back({
        ItemType::GRENADE,
        "Grenade",
        0,
        3,
        75,
        "Explosive dealing high area damage"
    });

    mItems.push_back({
        ItemType::ARMOR_VEST,
        "Armor Vest",
        0,
        1,
        150,
        "Protective vest that reduces incoming damage"
    });

    mItems.push_back({
        ItemType::SPEED_BOOST,
        "Speed Boost",
        0,
        3,
        60,
        "Temporarily increases movement and sprint speed"
    });

    mItems.push_back({
        ItemType::DAMAGE_BOOST,
        "Damage Boost",
        0,
        3,
        60,
        "Temporarily increases weapon damage output"
    });
}

int Inventory::findItemSlot(ItemType type) const {
    for (size_t i = 0; i < mItems.size(); ++i) {
        if (mItems[i].type == type) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool Inventory::addItem(ItemType type, int quantity) {
    if (quantity <= 0) return false;

    int slot = findItemSlot(type);
    if (slot == -1) return false;

    auto& item = mItems[slot];
    if (item.quantity >= item.maxStack) {
        return false;
    }

    int toAdd = std::min(quantity, item.maxStack - item.quantity);
    item.quantity += toAdd;
    LOGI("Inventory: Added %d of %s (Total: %d/%d)", toAdd, item.name.c_str(), item.quantity, item.maxStack);
    return true;
}

bool Inventory::removeItem(ItemType type, int quantity) {
    if (quantity <= 0) return false;

    int slot = findItemSlot(type);
    if (slot == -1) return false;

    auto& item = mItems[slot];
    if (item.quantity < quantity) {
        return false;
    }

    item.quantity -= quantity;
    LOGI("Inventory: Removed %d of %s (Remaining: %d)", quantity, item.name.c_str(), item.quantity);
    return true;
}

bool Inventory::hasItem(ItemType type, int minQuantity) const {
    return getItemCount(type) >= minQuantity;
}

int Inventory::getItemCount(ItemType type) const {
    int slot = findItemSlot(type);
    if (slot != -1) {
        return mItems[slot].quantity;
    }
    return 0;
}

bool Inventory::useItem(ItemType type) {
    return removeItem(type, 1);
}

void Inventory::clear() {
    for (auto& item : mItems) {
        item.quantity = 0;
    }
    LOGI("Inventory cleared");
}

} // namespace Game
