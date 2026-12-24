#ifndef HOA_GAME_TYPES_H
#define HOA_GAME_TYPES_H

#include "bn_array.h"
#include "bn_string_view.h"
#include <cstdint>

namespace hoa
{

enum class HeroClass : uint8_t
{
    WARRIOR = 0,
    MAGE = 1,
    ROGUE = 2
};

enum class Rarity : uint8_t
{
    COMMON = 0,
    UNCOMMON = 1,
    RARE = 2,
    EPIC = 3,
    LEGENDARY = 4
};

enum class ItemSlot : uint8_t
{
    WEAPON = 0,
    ARMOR = 1,
    HELMET = 2,
    RING = 3,
    AMULET = 4,
    COUNT = 5
};

struct Stats
{
    int16_t max_hp = 0;
    int16_t atk = 0;
    int16_t def = 0;
    int16_t spd = 0;
    int16_t crit = 0; // percentage 0..100

    constexpr Stats operator+(const Stats& other) const
    {
        return {
            static_cast<int16_t>(max_hp + other.max_hp),
            static_cast<int16_t>(atk + other.atk),
            static_cast<int16_t>(def + other.def),
            static_cast<int16_t>(spd + other.spd),
            static_cast<int16_t>(crit + other.crit)
        };
    }
};

struct Item
{
    bool valid = false;
    ItemSlot slot = ItemSlot::WEAPON;
    Rarity rarity = Rarity::COMMON;
    uint8_t level = 1;
    uint8_t name_id = 0;
    Stats bonus;
};

struct Hero
{
    HeroClass hero_class = HeroClass::WARRIOR;
    uint8_t level = 1;
    uint16_t xp = 0;
    uint32_t gold = 50;
    int16_t current_hp = 100;
    Stats base_stats;
    bn::array<Item, static_cast<int>(ItemSlot::COUNT)> equipment;

    Stats total_stats() const
    {
        Stats total = base_stats;
        for(const Item& item : equipment)
        {
            if(item.valid)
            {
                total = total + item.bonus;
            }
        }
        return total;
    }
};

inline bn::string_view class_name(HeroClass hc)
{
    switch(hc)
    {
        case HeroClass::WARRIOR: return "Warrior";
        case HeroClass::MAGE:    return "Mage";
        case HeroClass::ROGUE:   return "Rogue";
    }
    return "Hero";
}

inline bn::string_view rarity_name(Rarity r)
{
    switch(r)
    {
        case Rarity::COMMON:    return "Common";
        case Rarity::UNCOMMON:  return "Uncommon";
        case Rarity::RARE:      return "Rare";
        case Rarity::EPIC:      return "Epic";
        case Rarity::LEGENDARY: return "Legend";
    }
    return "Common";
}

inline bn::string_view slot_name(ItemSlot s)
{
    switch(s)
    {
        case ItemSlot::WEAPON: return "Weapon";
        case ItemSlot::ARMOR:  return "Armor";
        case ItemSlot::HELMET: return "Helmet";
        case ItemSlot::RING:   return "Ring";
        case ItemSlot::AMULET: return "Amulet";
        default:               return "Item";
    }
}

} // namespace hoa

#endif
