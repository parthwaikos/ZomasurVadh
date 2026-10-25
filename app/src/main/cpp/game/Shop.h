#pragma once
#include "Weapon.h"
#include "Inventory.h"
#include <vector>
#include <string>

namespace Game {

struct ShopWeaponEntry {
    WeaponType type;
    std::string name;
    int price;
    bool unlocked;
    std::string description;
};

struct ShopItemEntry {
    ItemType type;
    std::string name;
    int price;
    std::string description;
};

class Shop {
public:
    Shop();
    ~Shop() = default;
    void init();
    bool canBuyWeapon(WeaponType type, int playerCoins) const;
    int getWeaponPrice(WeaponType type) const;
    bool isWeaponUnlocked(WeaponType type) const;
    void unlockWeapon(WeaponType type);
    bool canBuyItem(ItemType type, int playerCoins) const;
    int getItemPrice(ItemType type) const;
    const std::vector<ShopWeaponEntry>& getWeaponEntries() const { return mWeapons; }
    const std::vector<ShopItemEntry>& getItemEntries() const { return mItems; }
private:
    void setupWeapons();
    void setupItems();
    std::vector<ShopWeaponEntry> mWeapons;
    std::vector<ShopItemEntry> mItems;
};
} // namespace Game
