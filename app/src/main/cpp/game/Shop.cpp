#include "Shop.h"
#include "Log.h"

namespace Game {

Shop::Shop() {
    init();
}

void Shop::init() {
    setupWeapons();
    setupItems();
    LOGI("Shop initialized (%zu weapons, %zu items)", mWeapons.size(), mItems.size());
}

void Shop::setupWeapons() {
    mWeapons.clear();

    mWeapons.push_back({
        WeaponType::PISTOL,
        "Pistol",
        0,
        true,
        "Standard sidearm, reliable and quick reloading"
    });

    mWeapons.push_back({
        WeaponType::ASSAULT_RIFLE,
        "Assault Rifle",
        500,
        false,
        "Fully automatic rifle with medium spread and high fire rate"
    });

    mWeapons.push_back({
        WeaponType::SHOTGUN,
        "Shotgun",
        400,
        false,
        "Devastating close-range weapon firing multiple pellets"
    });

    mWeapons.push_back({
        WeaponType::SNIPER,
        "Sniper",
        750,
        false,
        "Long-range high-damage precision rifle"
    });

    mWeapons.push_back({
        WeaponType::LMG,
        "LMG",
        1000,
        false,
        "Heavy machine gun with huge ammunition capacity"
    });
}

void Shop::setupItems() {
    mItems.clear();

    mItems.push_back({
        ItemType::HEALTH_PACK,
        "Health Pack",
        50,
        "Restores 50 health points"
    });

    mItems.push_back({
        ItemType::AMMO_PACK,
        "Ammo Pack",
        30,
        "Restores reserve ammo for all weapons"
    });

    mItems.push_back({
        ItemType::GRENADE,
        "Grenade",
        75,
        "Explosive dealing high area damage"
    });

    mItems.push_back({
        ItemType::ARMOR_VEST,
        "Armor Vest",
        150,
        "Protective vest that reduces incoming damage"
    });

    mItems.push_back({
        ItemType::SPEED_BOOST,
        "Speed Boost",
        60,
        "Temporarily increases movement and sprint speed"
    });

    mItems.push_back({
        ItemType::DAMAGE_BOOST,
        "Damage Boost",
        60,
        "Temporarily increases weapon damage output"
    });
}

bool Shop::canBuyWeapon(WeaponType type, int playerCoins) const {
    for (const auto& w : mWeapons) {
        if (w.type == type) {
            return !w.unlocked && playerCoins >= w.price;
        }
    }
    return false;
}

int Shop::getWeaponPrice(WeaponType type) const {
    for (const auto& w : mWeapons) {
        if (w.type == type) {
            return w.price;
        }
    }
    return -1;
}

bool Shop::isWeaponUnlocked(WeaponType type) const {
    for (const auto& w : mWeapons) {
        if (w.type == type) {
            return w.unlocked;
        }
    }
    return false;
}

void Shop::unlockWeapon(WeaponType type) {
    for (auto& w : mWeapons) {
        if (w.type == type) {
            w.unlocked = true;
            LOGI("Shop: Weapon '%s' unlocked!", w.name.c_str());
            return;
        }
    }
}

bool Shop::canBuyItem(ItemType type, int playerCoins) const {
    for (const auto& item : mItems) {
        if (item.type == type) {
            return playerCoins >= item.price;
        }
    }
    return false;
}

int Shop::getItemPrice(ItemType type) const {
    for (const auto& item : mItems) {
        if (item.type == type) {
            return item.price;
        }
    }
    return -1;
}

} // namespace Game
