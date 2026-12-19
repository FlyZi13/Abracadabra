#ifndef ABRACADABRA_SPELL_H
#define ABRACADABRA_SPELL_H

#include <string>
#include "Items/WeaponQuality.h"

using namespace std;

struct Spell {
    string name {"Заклинание"};
    unsigned int damage {1};
    WeaponQuality quality {WeaponQuality::Common};

    bool operator==(const Spell& other) const {
        return name == other.name && damage == other.damage && quality == other.quality;
    }

    bool operator!=(const Spell& other) const { return !(*this == other); }

    bool operator<(const Spell& other) const {
        if (damage != other.damage)
            return damage < other.damage;
        return quality < other.quality;
    }

    bool operator>(const Spell& other) const { return other < *this; }
};

#endif //ABRACADABRA_SPELL_H
