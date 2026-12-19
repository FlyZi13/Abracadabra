#ifndef ABRACADABRA_WEAPON_H
#define ABRACADABRA_WEAPON_H

#include <string>
#include "Items/WeaponQuality.h"

struct Weapon {
    std::string name{"Оружие"};
    unsigned int damage{1};
    WeaponQuality quality{WeaponQuality::Common};

    bool operator==(const Weapon& other) const {
        return name == other.name && damage == other.damage && quality == other.quality;
    }

    bool operator!=(const Weapon& other) const { return !(*this == other); }

    bool operator<(const Weapon& other) const {
        if (damage != other.damage)
            return damage < other.damage;
        return quality < other.quality;
    }

    bool operator>(const Weapon& other) const { return other < *this; }
    bool operator<=(const Weapon& other) const { return !(other < *this); }
    bool operator>=(const Weapon& other) const { return !(*this < other); }
};

#endif //ABRACADABRA_WEAPON_H
