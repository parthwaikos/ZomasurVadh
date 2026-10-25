#pragma once
#include <vector>
#include <string>

namespace Game {

enum class ItemType {
    HEALTH_PACK,
    AMMO_PACK,
    GRENADE,
    ARMOR_VEST,
    SPEED_BOOST,
    DAMAGE_BOOST
};

struct InventoryItem {
    ItemType type;
    std::string name;
    int quantity = 0;
    int maxStack = 10;
    int buyPrice = 0;
    std::string description;
};

class Inventory {
public:
    Inventory();
    ~Inventory() = default;
    bool addItem(ItemType type, int quantity = 1);
    bool removeItem(ItemType type, int quantity = 1);
    bool hasItem(ItemType type, int minQuantity = 1) const;
    int getItemCount(ItemType type) const;
    const std::vector<InventoryItem>& getItems() const { return mItems; }
    bool useItem(ItemType type);
    void clear();
private:
    void initializeSlots();
    int findItemSlot(ItemType type) const;
    std::vector<InventoryItem> mItems;
};
} // namespace Game
